"""Package the translated resources and versioned PSP title into the disc."""
import subprocess
from shutil import copyfile
from tools.src.patch_version import build_version_metadata


def replace_iso():
    build_version_metadata()
    target = "4_build/BakaPatched.iso"
    print("Copying game iso")
    copyfile("0_iso/Baka_to_Test_to_Shoukanjuu_Portable_JPN.iso", target)
    replacements = {
        "PSP_GAME/PARAM.SFO": "3_patched/PARAM.SFO",
        "PSP_GAME/SYSDIR/EBOOT.BIN": "3_patched/SYSDIR/EBOOT.BIN",
        **{"PSP_GAME/USRDIR/DATA/" + name: "3_patched/DATA/" + name
           for name in ("sc.cpk", "union.cpk", "lt.bin", "pr.bin", "MOV_PR.pmf", "ed.pmf")},
    }
    for member, source in replacements.items():
        print("Replacing " + member)
        subprocess.run(["tools/UmdReplace/UMD-replace.exe", target, member, source], check=True)


if __name__ == "__main__":
    replace_iso()
