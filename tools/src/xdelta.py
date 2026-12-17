"""Create a versioned ISO patch and check its decoded output."""

import hashlib
import os
import subprocess
import tempfile
from pathlib import Path

from tools.src.patch_version import version_spec


def file_hash(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as source:
        for block in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(block)
    return digest.digest()


def build_xdelta(
    original_iso="0_iso/Baka_to_Test_to_Shoukanjuu_Portable_JPN.iso",
    translated_iso="4_build/BakaPatched.iso",
    output=None,
):
    if output is None:
        output = "4_build/BakaPatched-{}.xdelta".format(version_spec()["version"])
    output = Path(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    xdelta = "tools/Xdelta3/xdelta3.exe"
    with tempfile.TemporaryDirectory(prefix="xdelta-", dir=output.parent) as folder:
        patch = Path(folder) / "translation.xdelta"
        decoded = Path(folder) / "decoded.iso"
        subprocess.run(
            [
                xdelta,
                "-e",
                "-9",
                "-A",
                "-s",
                str(original_iso),
                str(translated_iso),
                str(patch),
            ],
            check=True,
        )
        subprocess.run(
            [xdelta, "-d", "-s", str(original_iso), str(patch), str(decoded)],
            check=True,
        )
        if file_hash(decoded) != file_hash(translated_iso):
            raise ValueError("Decoded xdelta patch does not match the translated ISO")
        os.replace(patch, output)
    print("Built " + str(output))
    return output


if __name__ == "__main__":
    build_xdelta()
