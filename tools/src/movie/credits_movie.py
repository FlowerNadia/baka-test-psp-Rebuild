"""Extract and rebuild the ending's baked-in credits from editable sources."""

import bisect
import hashlib
import json
import os
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

from tools.src.movie.rules_movie import elementary_streams, ffmpeg, muxer

SOURCE_HASH = "92c733ad47e8c34e5d863bae2e9379f37f6bfe68a17803bd104d3f0a82840dea"
WIDTH, HEIGHT, FRAMES = 480, 272, 1530
FPS = "30000/1001"


def original_movie():
    data = Path("0_original/DATA/ed.pmf").read_bytes()
    if hashlib.sha256(data).hexdigest() != SOURCE_HASH:
        raise ValueError("ed.pmf does not match the verified Japanese source")
    if (
        data[:12] != b"PSMF0015\0\0\x08\0"
        or int.from_bytes(data[12:16], "big") != len(data) - 0x800
    ):
        raise ValueError("Invalid ending PSMF header")
    return data


def decoded_frames(video, work):
    """Decode linearly: seeking the container can lose PSP AVC reference data."""
    avc = Path(work) / ("source.pmf" if video[:4] == b"PSMF" else "source.264")
    avc.write_bytes(video)
    with (Path(work) / "decode.log").open("wb") as errors:
        process = subprocess.Popen(
            [
                ffmpeg(),
                "-hide_banner",
                "-loglevel",
                "error",
                "-i",
                str(avc),
                "-map",
                "0:v:0",
                "-vsync",
                "0",
                "-pix_fmt",
                "rgb24",
                "-f",
                "rawvideo",
                "pipe:1",
            ],
            stdout=subprocess.PIPE,
            stderr=errors,
        )
        try:
            for number in range(FRAMES):
                data = process.stdout.read(WIDTH * HEIGHT * 3)
                if len(data) != WIDTH * HEIGHT * 3:
                    raise ValueError("Ending video is missing frame " + str(number))
                yield number, np.frombuffer(data, np.uint8).reshape(HEIGHT, WIDTH, 3)
            if process.stdout.read(1):
                raise ValueError("Ending video has unexpected extra frames")
            if process.wait() != 0:
                raise ValueError("Ending decoder failed")
        finally:
            process.stdout.close()
            if process.poll() is None:
                process.terminate()
                process.wait()
    if (Path(work) / "decode.log").stat().st_size:
        raise ValueError(
            "Ending decoder reported damaged frames: "
            + (Path(work) / "decode.log").read_text(errors="replace")
        )


def dump_credits_movie():
    data = original_movie()
    streams = elementary_streams(data, 0x800)
    folder = Path("1_extracted/movie/ed")
    folder.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="credits-dump-") as work:
        count = 0
        for number, pixels in decoded_frames(streams[0xE0], work):
            if number % 30 == 15:
                Image.fromarray(pixels).save(folder / ("frame-%04d.png" % number))
            count += 1
    report = dict(
        source_pmf_sha256=SOURCE_HASH,
        frames=count,
        fps=FPS,
        size=[WIDTH, HEIGHT],
        video_sha256=hashlib.sha256(streams[0xE0]).hexdigest(),
        audio_sha256=hashlib.sha256(streams[0xBD]).hexdigest(),
        audio_access_units=len(streams[0xBD]) // 752,
        sample_note="Every frame decoded without seeking; lossless samples every 30 frames.",
    )
    (folder / "source-report.json").write_text(json.dumps(report, indent=2) + "\n")
    print("Extracted ending credits: 1530 frames and source audio")
    return report


def original_audio_wave(audio):
    if len(audio) != 1102 * 752 or any(
        audio[p : p + 8] != bytes.fromhex("0fd0285c00000000")
        for p in range(0, len(audio), 752)
    ):
        raise ValueError("Ending ATRAC3plus access units changed")
    fmt = struct.pack("<HHIIHH", 0xFFFE, 2, 44100, 16000, 744, 0)
    body = (
        b"fmt "
        + struct.pack("<I", len(fmt))
        + fmt
        + b"data"
        + struct.pack("<I", len(audio))
        + audio
    )
    return b"RIFF" + struct.pack("<I", len(body) + 4) + b"WAVE" + body


def no_reorder_timestamps(stream):
    """Zero-B-frame AVC decodes and presents each stamped picture together.

    A PES timestamp belongs to its first commencing access unit. The shared
    muxer can select a neighboring frame at packet boundaries. Derive the
    correct index from the actual AUD offsets, with DTS equal to PTS for our
    zero-B-frame encode. Neither elementary stream nor MOV_PR is changed.
    """
    video = elementary_streams(stream)[0xE0]
    starts = []
    position = 0
    while True:
        position = video.find(b"\0\0\x01\x09", position)
        if position < 0:
            break
        starts.append(
            position - 1 if position and video[position - 1] == 0 else position
        )
        position += 4
    if len(starts) != FRAMES:
        raise ValueError("Ending AVC access-unit count changed")

    def stamp(value, prefix):
        return bytes(
            [
                (prefix << 4) | ((value >> 29) & 14) | 1,
                (value >> 22) & 255,
                ((value >> 14) & 254) | 1,
                (value >> 7) & 255,
                ((value << 1) & 254) | 1,
            ]
        )

    result = bytearray(stream)
    offset = 0
    changed = 0
    video_offset = 0
    previous = -1
    while offset < len(result):
        if result[offset : offset + 4] == b"\0\0\x01\xb9":
            break
        if result[offset : offset + 3] != b"\0\0\x01":
            if not any(result[offset:]):
                break
            raise ValueError("Invalid ending PES packet boundary")
        kind = result[offset + 3]
        if kind == 0xBA:
            offset += 14 + (result[offset + 13] & 7)
            continue
        size = int.from_bytes(result[offset + 4 : offset + 6], "big")
        end = offset + 6 + size
        if end > len(result):
            raise ValueError("Truncated ending PES packet")
        if kind == 0xE0:
            payload = offset + 9 + result[offset + 8]
            size = end - payload
            if result[offset + 7] & 0xC0:
                # IDR packets also carry the native three-byte PES extension.
                # Preserve it exactly; it is separate from the timestamps.
                if (result[offset + 7], result[offset + 8]) not in [
                    (0xC0, 10),
                    (0xC1, 13),
                ]:
                    raise ValueError("Unsupported ending video PES timestamps")
                index = bisect.bisect_left(starts, video_offset)
                if index < len(starts) and starts[index] < video_offset + size:
                    if index <= previous:
                        raise ValueError(
                            "Ending video timestamps are not strictly increasing"
                        )
                    pts = 90000 + index * 3003
                    result[offset + 9 : offset + 14] = stamp(pts, 3)
                    result[offset + 14 : offset + 19] = stamp(pts, 1)
                    previous = index
                    changed += 1
                else:
                    extension = result[offset + 19 : offset + 9 + result[offset + 8]]
                    result[offset + 7] &= 0x3F
                    result[offset + 9 : offset + 9 + result[offset + 8]] = (
                        extension + bytes([255]) * 10
                    )
            video_offset += size
        offset = end
    if not changed:
        raise ValueError("Ending video has no timestamped PES packets")
    return bytes(result), changed


def build_credits_movie():
    from tools.src.movie.credits_backgrounds import (
        CG_SEQUENCE,
        legal_reference,
        remove_old_letters,
    )
    from tools.src.movie.credits_text import layout_credits, overlay_credits

    original = original_movie()
    streams = elementary_streams(original, 0x800)
    sections, legal, report = layout_credits()
    folder = Path("4_build/ending-credits")
    folder.mkdir(parents=True, exist_ok=True)
    for section in sections:
        section["image"].save(folder / (section["name"] + "-scroll.png"))
    legal.save(folder / "copyright.png")
    reports = []
    build_root = Path("4_build").resolve()
    with tempfile.TemporaryDirectory(
        prefix="baka-credits-", dir=build_root
    ) as directory:
        work = Path(directory).resolve()
        if not work.is_relative_to(build_root):
            raise ValueError("Ending workspace escaped build root")
        footer = legal_reference(streams[0xE0], work)
        avc = work / "credits.264"
        expected = work / "expected.rgb"
        wave = work / "original-audio.wav"
        mps = work / "credits.mps"
        encoder = ffmpeg()
        command = [
            encoder,
            "-hide_banner",
            "-loglevel",
            "error",
            "-f",
            "rawvideo",
            "-pixel_format",
            "rgb24",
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
            "10",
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
            str(avc),
        ]
        with (work / "encode.log").open("wb") as errors, expected.open(
            "wb"
        ) as reference:
            process = subprocess.Popen(command, stdin=subprocess.PIPE, stderr=errors)
            try:
                for number, pixels in decoded_frames(streams[0xE0], work):
                    clean, frame_report = remove_old_letters(number, pixels, footer)
                    rendered = overlay_credits(
                        number, clean, sections, legal, frame_report["legal_alpha"]
                    )
                    frame = rendered.tobytes()
                    process.stdin.write(frame)
                    reference.write(frame)
                    reports.append(frame_report)
                    if number in [45, 210, 285, 390, 510, 690, 900, 1110, 1395, 1495]:
                        Image.fromarray(rendered).save(
                            folder / ("rendered-%04d.png" % number)
                        )
                    if number % 150 == 0:
                        print("Rendering translated ending frame", number, flush=True)
                process.stdin.close()
                if process.wait() != 0:
                    raise ValueError("Ending encoder failed")
            finally:
                if process.poll() is None:
                    process.terminate()
                    process.wait()
        wave.write_bytes(original_audio_wave(streams[0xBD]))
        dotnet, assembly, muxer_hash = muxer(work)
        subprocess.run([dotnet, assembly, str(avc), str(wave), str(mps)], check=True)
        stream, timestamp_packets = no_reorder_timestamps(mps.read_bytes())
        rebuilt = elementary_streams(stream)
        if (
            len(stream) % 2048
            or rebuilt[0xBD] != streams[0xBD]
            or rebuilt[0xE0] != avc.read_bytes()
        ):
            raise ValueError("Ending remux changed video or original ATRAC bytes")
        header = bytearray(original[:0x800])
        struct.pack_into(">I", header, 12, len(stream))
        candidate = work / "ed.pmf"
        candidate.write_bytes(header + stream)
        proof = folder / (
            "container-"
            + hashlib.sha256(candidate.read_bytes()).hexdigest()[:16]
            + ".pmf"
        )
        if not proof.exists():
            shutil.copyfile(candidate, proof)
        frame_errors = []
        ink_errors = []
        with expected.open("rb") as reference:
            for number, pixels in decoded_frames(candidate.read_bytes(), work):
                frame = np.frombuffer(
                    reference.read(WIDTH * HEIGHT * 3), np.uint8
                ).reshape(HEIGHT, WIDTH, 3)
                error = np.abs(pixels.astype(np.int16) - frame.astype(np.int16))
                frame_errors.append(float(error.mean()))
                mask = frame.max(axis=2) > 160
                ink_errors.append(float(error[mask].mean()) if mask.any() else 0)
                if number in [285, 690, 1110, 1395, 1495]:
                    Image.fromarray(pixels).save(folder / ("decoded-%04d.png" % number))
        (folder / "decode-quality.json").write_text(
            json.dumps(
                dict(
                    container_sha256=hashlib.sha256(candidate.read_bytes()).hexdigest(),
                    frame_errors=frame_errors,
                    ink_errors=ink_errors,
                ),
                indent=2,
            )
            + "\n"
        )
        if max(frame_errors) > 4 or max(ink_errors) > 18:
            raise ValueError(
                "Ending decode damaged translated lettering: frame %.3f, ink %.3f"
                % (max(frame_errors), max(ink_errors))
            )
        shutil.copyfile(
            work / "decode.log", folder / "decoded-container-diagnostics.log"
        )
        output = Path("3_patched/DATA/ed.pmf")
        output.parent.mkdir(parents=True, exist_ok=True)
        report.update(
            source_pmf_sha256=SOURCE_HASH,
            frames=FRAMES,
            fps=FPS,
            width=WIDTH,
            height=HEIGHT,
            original_audio_au_count=1102,
            original_audio_sha256=hashlib.sha256(streams[0xBD]).hexdigest(),
            zero_b_frame_dts_equals_pts=True,
            video_pts_matches_first_access_unit=True,
            video_timestamp_packets=timestamp_packets,
            audio_preserved_exactly=True,
            psmf_header_preserved_except_stream_size=True,
            decoded_max_frame_error=max(frame_errors),
            decoded_max_ink_error=max(ink_errors),
            background_resources=list(CG_SEQUENCE),
            background_max_fit_mse=max(r["fit_mse"] for r in reports),
            native_publisher_logos_preserved=True,
            muxer_source_sha256=muxer_hash,
            output_sha256=hashlib.sha256(candidate.read_bytes()).hexdigest(),
            output_bytes=candidate.stat().st_size,
        )
        os.replace(candidate, output)
    (folder / "build-report.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    (folder / "background-frames.json").write_text(json.dumps(reports, indent=2) + "\n")
    print(
        "Built ed.pmf: 1530 frames",
        flush=True,
    )
    return report


if __name__ == "__main__":
    import sys

    if len(sys.argv) > 1 and sys.argv[1] == "build":
        build_credits_movie()
    else:
        dump_credits_movie()
