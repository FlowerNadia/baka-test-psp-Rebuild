"""Rebuild the prologue rules crawl, retaining its timing and ATRAC audio."""

import hashlib
import json
import os
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageDraw, ImageFont

SOURCE_HASH = "3caa07b37eb6edca98f8a54f97004c7bccc3b189ca532f0bcc47db9d31cb80ba"
WIDTH, HEIGHT, FRAMES = 480, 272, 120
FPS = "30000/1001"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def ffmpeg():
    executable = os.environ.get("BAKA_FFMPEG") or shutil.which("ffmpeg")
    if not executable or not Path(executable).is_file():
        raise FileNotFoundError(
            "FFmpeg with libx264 is required; set BAKA_FFMPEG or add it to PATH"
        )
    return str(Path(executable).resolve())


def original_movie():
    data = Path("0_original/DATA/MOV_PR.pmf").read_bytes()
    if digest(data) != SOURCE_HASH:
        raise ValueError("MOV_PR.pmf does not match the verified Japanese v1.01 source")
    if (
        data[:12] != b"PSMF0015\0\0\x08\0"
        or int.from_bytes(data[12:16], "big") != len(data) - 0x800
    ):
        raise ValueError("Invalid source PSMF header")
    return data


def elementary_streams(data, offset=0):
    """Length-aware PS parser: never scan for start codes inside encoded bytes."""
    streams = {0xE0: bytearray(), 0xBD: bytearray()}
    while offset < len(data):
        if data[offset : offset + 4] == b"\0\0\x01\xb9":
            if any(data[offset + 4 :]):
                raise ValueError("Non-padding bytes after MPEG end marker")
            break
        if data[offset : offset + 3] != b"\0\0\x01":
            if not any(data[offset:]):
                break
            raise ValueError("Invalid MPEG packet boundary at {}".format(offset))
        kind = data[offset + 3]
        if kind == 0xBA:
            offset += 14 + (data[offset + 13] & 7)
            continue
        size = int.from_bytes(data[offset + 4 : offset + 6], "big")
        end = offset + size + 6
        if end > len(data):
            raise ValueError("Truncated MPEG packet")
        if kind in streams:
            start = offset + 9 + data[offset + 8]
            if kind == 0xBD:
                # Channel/substream are followed by a changing AU offset.
                if data[start : start + 2] != b"\0\0":
                    raise ValueError("Unexpected ATRAC channel")
                start += 4
            if start > end:
                raise ValueError("Invalid PES header size")
            streams[kind].extend(data[start:end])
        elif kind not in [0xBB, 0xBE, 0xBF]:
            raise ValueError("Unexpected MPEG stream {:02x}".format(kind))
        offset = end
    return {key: bytes(value) for key, value in streams.items()}


def audio_wave(audio):
    # The original has 89 ATRAC3plus AUs, each 8 header bytes + 744 coded bytes.
    if len(audio) != 89 * 752 or any(
        audio[pos : pos + 8] != bytes.fromhex("0fd0285c00000000")
        for pos in range(0, len(audio), 752)
    ):
        raise ValueError("Original ATRAC access units have an unexpected format")
    fmt = struct.pack("<HHIIHH", 0xFFFE, 2, 44100, 16000, 744, 0)
    chunks = (
        b"fmt "
        + struct.pack("<I", len(fmt))
        + fmt
        + b"data"
        + struct.pack("<I", len(audio))
        + audio
    )
    return b"RIFF" + struct.pack("<I", len(chunks) + 4) + b"WAVE" + chunks


def layout_translation():
    english = Path("scripts/MOV_PR.en.txt").read_text(encoding="utf-8")
    japanese = Path("scripts/MOV_PR.ja.txt").read_text(encoding="utf-8")
    paragraphs = english.strip().split("\n\n")
    if len(paragraphs) != 20 or len(japanese.strip().split("\n\n")) != 20:
        raise ValueError("Rules source and translation must contain all 20 paragraphs")
    font_path = Path(
        os.environ.get("BAKA_RULES_FONT")
        or str(Path(os.environ.get("WINDIR", "C:/Windows")) / "Fonts/timesbd.ttf")
    )
    face = freetype.Face(str(font_path))
    if any(not face.get_char_index(c) for c in set(english) if not c.isspace()):
        raise ValueError("Rules text contains an unsupported glyph")
    font = ImageFont.truetype(str(font_path), 16)
    lines, ranges = [], []
    for paragraph in paragraphs:
        first, current = len(lines), ""
        for word in paragraph.split():
            if font.getlength(word) > 420:
                raise ValueError(
                    "Rules word exceeds the 420-pixel movie width"
                )
            candidate = current + " " + word if current else word
            if font.getlength(candidate) > 420:
                lines.append(current)
                current = word
            else:
                current = candidate
        if current:
            lines.append(current)
        ranges.append([first, len(lines)])
    if " ".join(lines).split() != english.split():
        raise ValueError("Rules layout changed the translation wording")
    scroll = Image.new("L", (WIDTH, len(lines) * 24 + 12))
    draw = ImageDraw.Draw(scroll)
    for index, line in enumerate(lines):
        box = draw.textbbox((30, index * 24 + 4), line, font=font)
        if box[0] < 30 or box[2] > 450 or box[3] > (index + 1) * 24:
            raise ValueError("Rules text would paint outside its line")
        draw.text((30, index * 24 + 4), line, font=font, fill=255)
        if not any(
            scroll_offset(scroll.height, number) <= index * 24
            and scroll_offset(scroll.height, number) + HEIGHT >= (index + 1) * 24
            for number in range(3, 117)
        ):
            raise ValueError(
                "The native movie timing cannot show an entire translated line"
            )
    return scroll, {
        "paragraphs": paragraphs,
        "paragraph_line_ranges": ranges,
        "lines": lines,
        "font": str(font_path),
        "font_sha256": digest(font_path.read_bytes()),
        "translation_sha256": digest(english.encode("utf-8")),
        "japanese_dump_sha256": digest(japanese.encode("utf-8")),
    }


def scroll_offset(height, number):
    return round((number - 3) * (height + HEIGHT) / 113) - HEIGHT


def scroll_frame(scroll, number):
    if number < 3 or number >= 117:
        return Image.new("L", (WIDTH, HEIGHT))
    offset = scroll_offset(scroll.height, number)
    return scroll.crop((0, offset, WIDTH, offset + HEIGHT))


def muxer(work):
    project = Path("tools/src/movie/muxer/MovieMuxer.csproj").resolve()
    sources = sorted(project.parent.rglob("*.cs")) + [project]
    source_hash = digest(b"".join(p.name.encode() + p.read_bytes() for p in sources))
    target = Path("4_build/movie-tools") / source_hash[:16]
    assembly = target / "BakaMovieMuxer.dll"
    dotnet = shutil.which("dotnet")
    if not dotnet:
        raise FileNotFoundError(
            ".NET SDK 6 or newer is required to build the open PSMF muxer"
        )
    if not assembly.is_file():
        target.mkdir(parents=True, exist_ok=True)
        intermediate = work / "dotnet-obj"
        subprocess.run(
            [
                dotnet,
                "build",
                str(project),
                "--nologo",
                "-v:q",
                "-o",
                str(target.resolve()),
                "-p:BaseIntermediateOutputPath=" + str(intermediate.resolve()) + os.sep,
            ],
            check=True,
        )
    return dotnet, str(assembly.resolve()), source_hash


def build_rules_movie():
    data = original_movie()
    original = elementary_streams(data, 0x800)
    scroll, report = layout_translation()
    Path("4_build").mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="baka-rules-", dir="4_build") as directory:
        work = Path(directory).resolve()
        h264, wave, mps = (
            work / "rules.264",
            work / "original-audio.wav",
            work / "rules.mps",
        )
        encoder = ffmpeg()
        command = [
            encoder,
            "-hide_banner",
            "-loglevel",
            "error",
            "-y",
            "-f",
            "rawvideo",
            "-pixel_format",
            "gray",
            "-video_size",
            "480x272",
            "-framerate",
            FPS,
            "-i",
            "pipe:0",
            "-an",
            "-c:v",
            "libx264",
            "-preset",
            "slow",
            "-profile:v",
            "main",
            "-level:v",
            "2.1",
            "-pix_fmt",
            "yuv420p",
            "-crf",
            "18",
            "-maxrate",
            "4000k",
            "-bufsize",
            "4000k",
            "-refs",
            "1",
            "-bf",
            "0",
            "-g",
            "60",
            "-keyint_min",
            "60",
            "-sc_threshold",
            "0",
            "-threads",
            "1",
            "-x264-params",
            "aud=1:repeat-headers=1:nal-hrd=vbr:force-cfr=1",
            "-f",
            "h264",
            str(h264),
        ]
        frames = b"".join(
            scroll_frame(scroll, index).tobytes() for index in range(FRAMES)
        )
        subprocess.run(command, input=frames, check=True)
        wave.write_bytes(audio_wave(original[0xBD]))
        dotnet, assembly, source_hash = muxer(work)
        subprocess.run([dotnet, assembly, str(h264), str(wave), str(mps)], check=True)
        stream = mps.read_bytes()
        if len(stream) % 2048 or not stream.startswith(b"\0\0\x01\xBA"):
            raise ValueError("Muxer returned an invalid MPEG sector stream")
        rebuilt = elementary_streams(stream)
        if rebuilt[0xBD] != original[0xBD]:
            raise ValueError("Movie muxing changed the original ATRAC audio")
        if rebuilt[0xE0] != h264.read_bytes():
            raise ValueError("Movie muxing changed or truncated encoded video")
        header = bytearray(data[:0x800])
        struct.pack_into(">I", header, 12, len(stream))
        candidate = work / "MOV_PR.pmf"
        candidate.write_bytes(header + stream)
        # Decode the actual PSMF, not just the raw encoder output. Confirm all
        # frames, including both blank ends, survive muxing in the right order.
        decoded = subprocess.run(
            [
                encoder,
                "-hide_banner",
                "-loglevel",
                "error",
                "-i",
                str(candidate),
                "-map",
                "0:v:0",
                "-vsync",
                "0",
                "-f",
                "rawvideo",
                "-pix_fmt",
                "gray",
                "pipe:1",
            ],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            check=True,
        ).stdout
        if len(decoded) != len(frames):
            raise ValueError(
                "Rules movie did not decode to exactly 120 frames"
            )
        error = (
            np.abs(
                np.frombuffer(decoded, np.uint8).astype(np.int16)
                - np.frombuffer(frames, np.uint8).astype(np.int16)
            )
            .reshape(FRAMES, -1)
            .mean(axis=1)
        )
        if error.max() > 3:
            raise ValueError(
                "Rules movie decode differs from the full rendered translation: {}".format(
                    error.max()
                )
            )
        report.update(
            {
                "source_pmf_sha256": SOURCE_HASH,
                "frames": FRAMES,
                "fps": FPS,
                "width": WIDTH,
                "height": HEIGHT,
                "original_audio_au_count": 89,
                "original_audio_sha256": digest(original[0xBD]),
                "audio_preserved_exactly": True,
                "psmf_header_preserved_except_stream_size": True,
                "muxer_source_sha256": source_hash,
                "ffmpeg_sha256": digest(Path(encoder).read_bytes()),
                "decoded_frame_max_mean_error": float(error.max()),
                "output_sha256": digest(candidate.read_bytes()),
                "output_bytes": candidate.stat().st_size,
                "translation_word_count": len(" ".join(report["lines"]).split()),
            }
        )
        output = Path("3_patched/DATA/MOV_PR.pmf")
        output.parent.mkdir(parents=True, exist_ok=True)
        os.replace(str(candidate), str(output))
    folder = Path("4_build/MOV_PR")
    folder.mkdir(exist_ok=True)
    scroll.save(folder / "english-scroll.png")
    for number in [12, 30, 60, 90, 108]:
        scroll_frame(scroll, number).save(folder / ("english-frame-%03d.png" % number))
    (folder / "build-report.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    print(
        "Built MOV_PR.pmf: {} words, 120 frames".format(
            report["translation_word_count"]
        )
    )
    return report


def dump_rules_movie():
    data = original_movie()
    folder = Path("1_extracted/movie/MOV_PR")
    folder.mkdir(parents=True, exist_ok=True)
    streams = elementary_streams(data, 0x800)
    (folder / "original.264").write_bytes(streams[0xE0])
    (folder / "original-audio.wav").write_bytes(audio_wave(streams[0xBD]))
    raw = subprocess.run(
        [
            ffmpeg(),
            "-hide_banner",
            "-loglevel",
            "error",
            "-i",
            "0_original/DATA/MOV_PR.pmf",
            "-map",
            "0:v:0",
            "-vsync",
            "0",
            "-pix_fmt",
            "gray",
            "-f",
            "rawvideo",
            "pipe:1",
        ],
        stdout=subprocess.PIPE,
        check=True,
    ).stdout
    images = np.frombuffer(raw, np.uint8).reshape(FRAMES, HEIGHT, WIDTH)
    positions = [0]
    for previous, current in zip(images, images[1:]):
        if previous.mean() < 1 or current.mean() < 1:
            shift = 0
        else:
            costs = [
                np.abs(
                    previous[shift:, 24:456].astype(np.int16)
                    - current[: HEIGHT - shift, 24:456].astype(np.int16)
                ).mean()
                for shift in range(41)
            ]
            shift = int(np.argmin(costs))
        positions.append(positions[-1] + shift)
    canvas = np.zeros((positions[-1] + HEIGHT, WIDTH), np.uint8)
    quality = np.zeros(canvas.shape[0], np.int16)
    for number, (image, top) in enumerate(zip(images, positions)):
        Image.fromarray(image).save(folder / ("frame-%03d.png" % number))
        for row in range(HEIGHT):
            score = min(row + 1, HEIGHT - row)
            if score > quality[top + row]:
                canvas[top + row] = image[row]
                quality[top + row] = score
    Image.fromarray(canvas).save(folder / "original-scroll.png")
    shutil.copyfile("scripts/MOV_PR.ja.txt", folder / "transcript.ja.txt")
    (folder / "dump-report.json").write_text(
        json.dumps(
            {
                "source_sha256": SOURCE_HASH,
                "frames": FRAMES,
                "stitch_frame_offsets": positions,
                "transcript": "scripts/MOV_PR.ja.txt; checked manually against the decoded crawl",
            },
            indent=2,
        )
    )
    print(
        "Dumped 120 rules frames, audio and transcript to",
        folder,
    )


if __name__ == "__main__":
    import sys

    (
        dump_rules_movie()
        if len(sys.argv) > 1 and sys.argv[1] == "dump"
        else build_rules_movie()
    )
