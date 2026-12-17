"""Extract voice cues and their native directory to an audio catalog.

Use --decoder path/to/vgmstream-cli.exe to also decode WAV files.
"""

import argparse
import hashlib
import json
import shutil
import struct
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def dump_catalog(eboot, source, output, decoder=None):
    executable = Path(eboot).read_bytes()
    names = [
        row["translation"]
        for row in json.loads(
            (ROOT / "scripts/options_menu.json").read_text(encoding="utf-8")
        )["characters"]
    ]

    # Decrypted PSP PRX load segment starts at file C0. These tables contain
    # integer member IDs/counts, so relocation cannot affect their values.
    def table(address, index):
        return struct.unpack_from(
            "<I", executable, address - 0x08804000 + 0xC0 + index * 4
        )[0]

    rows = []
    expected = 33
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    audio = output / "audio"
    audio.mkdir(exist_ok=True)
    for group in range(107):
        start, count = table(0x08930D38, group), table(0x08930EE4, group)
        if start != expected or count != (11 if group in (94, 95) else 9):
            raise ValueError("Unrecognized cue directory at group %d" % group)
        for character in range(count):
            clip = start + character
            original = Path(source) / ("%05d.bin" % clip)
            data = original.read_bytes()
            if data[:2] != b"\x80\x00" or data[4] != 0x11 or data[7] != 1:
                raise ValueError("Expected original mono CRI AHX clip: %s" % original)
            rate, samples = struct.unpack_from(">II", data, 8)
            if rate != 22050 or samples <= 0:
                raise ValueError("Invalid cue audio header")
            ahx, wav = audio / ("%05d.ahx" % clip), audio / ("%05d.wav" % clip)
            if not ahx.exists() or sha256(ahx.read_bytes()) != sha256(data):
                shutil.copyfile(original, ahx)
            if decoder and not wav.exists():
                subprocess.run(
                    [str(Path(decoder).resolve()), "-o", str(wav), str(ahx)],
                    check=True,
                    stdout=subprocess.DEVNULL,
                )
            context = (
                "Turn start"
                if group <= 4
                else (
                    "Roulette result"
                    if 7 <= group <= 9
                    else "Movement" if 10 <= group <= 30 else "Cue group %d" % group
                )
            )
            rows.append(
                dict(
                    key="union_%05d" % clip,
                    clip_id=clip,
                    primary_id=clip - 33,
                    group=group,
                    character=character,
                    speaker=names[character],
                    context=context,
                    japanese="",
                    english="",
                    status="untranscribed",
                    duration_cs=(samples * 100 + rate - 1) // rate,
                    audio="audio/%05d.wav" % clip,
                    source_sha256=sha256(data),
                )
            )
        expected += count
    if expected != 1000 or len(rows) != 967:
        raise ValueError("Incomplete short-voice catalogue")
    document = dict(
        directory_addresses=["0x08930D38", "0x08930EE4"],
        source_eboot_sha256=sha256(executable),
        clips=rows,
    )
    (output / "catalog.json").write_text(
        json.dumps(document, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    return document


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--eboot", default="1_extracted/EBOOT.BIN")
    p.add_argument("--source", default="1_extracted/union")
    p.add_argument("--output", default="1_extracted/voice-cues")
    p.add_argument("--decoder")
    args = p.parse_args()
    result = dump_catalog(args.eboot, args.source, args.output, args.decoder)
    print("Dumped %d original voice cues across 107 groups." % len(result["clips"]))


if __name__ == "__main__":
    main()
