import subprocess
from pathlib import Path


def union_pack():
    sources = sorted(Path("1_extracted/union").glob("*.bin"), key=lambda source: int(source.stem))
    if not sources:
        raise ValueError("No original union members found")
    csv_path = Path("3_patched/union.csv")
    with csv_path.open("w") as csv:
        for source in sources:
            patched = Path("2_translated/union") / source.name
            selected = patched if patched.is_file() else source
            csv.write("{},,{},Uncompress\n".format(str(selected), int(source.stem)))
    subprocess.run([
        "tools/crifilesystem/cpkmakec.exe", str(csv_path),
        "-mode=ID", "-mask", "3_patched/DATA/union.cpk",
    ], check=True)
if __name__ == "__main__":
    union_pack()
