# Building the patch

Run from the repository root on Windows with Python 3.10.

## Requirements

- Python packages: `py -3.10 -m pip install -r requirements.txt`.
- `psp-gcc` on PATH for the native subtitle and menu objects.
- FFmpeg with libx264, and .NET SDK 6 or newer for the movie muxer.
  The muxer targets .NET 6; if using a newer SDK, also install the .NET 6
  runtime. Check that `dotnet --list-runtimes` includes `Microsoft.NETCore.App 6.*`.
- The bundled Armips, DecEboot, Baka, CRI, UMD replacement and xdelta3 tools.
- Locally supplied `FOT-RodinWanpaku Pro EB.otf` and
  `FOT-RodinWanpaku Pro M.otf` in `tools/src/eboot`, plus the Windows fonts
  used by the image generators. Supply these fonts locally. Movie font
  and FFmpeg paths can be overridden; see the
  [movie README](../tools/src/movie/README.md).

Place the original disc at
`0_iso/Baka_to_Test_to_Shoukanjuu_Portable_JPN.iso`. Its extracted data belongs
in `0_original/DATA` and its executable in `0_original/SYSDIR/EBOOT.BIN`.
The existing `1_extracted/sc` and `1_extracted/union` files are build inputs.
`tools/src/eboot/test.o` is the pinned GCC 8.2.0 helper object used by the
native image conversion hooks; its source is `test.c`. Retain that object
when reproducing the reference ROM.

```
py -3.10 -X utf8 Insert.py
```

Outputs: `4_build/BakaPatched.iso` and `4_build/BakaPatched-<version>.xdelta`.
The build verifies that decoding the patch reproduces the ISO. Intermediate
files go in `3_patched`; previews and reports go in `3_patched/previews` and `4_build`.

Apply the patch with `xdelta3 -d -s original.iso patch.xdelta translated.iso`.

## Reference build

The [reference environment](reference-build.json) records Python 3.10.10,
GCC 8.2.0, FFmpeg 4.2.3, .NET SDK 9.0.309 with runtime 6.0.36, font hashes
and tool hashes used for the 0.9pre ROM. Package versions are pinned in
`requirements.txt`. Different compilers, rasterizers or encoders can change
output bytes.

The xdelta decode check compares against the ISO just built. To check the
reference release, compare both output hashes with `reference-build.json`:

```powershell
Get-FileHash 4_build/BakaPatched.iso, 4_build/BakaPatched-0.9pre.xdelta -Algorithm SHA256
```

## Editing translations

| Content | Source |
| --- | --- |
| Story and board dialogue | `2_translated/txt/*.txt` |
| EBOOT strings and character names | EBOOT workbook, `ebootStrs` |
| Menus, image captions and PSP dialogs | EBOOT workbook, `UI additions` |
| Unscripted voice lines | [Voice-cue workbook](voice-subtitles.md) |
| Prologue rules movie | `scripts/MOV_PR.ja.txt` and `scripts/MOV_PR.en.txt` |
| Classroom blackboard | `scripts/blackboard_rules.json`, `rules` |
| Ending credits | EBOOT workbook, `ed_*` keys; `scripts/ending_credits.json` |

The EBOOT workbook is `scripts/Baka__Test_Portable_Eboot_text.xlsx`.
The story and board-dialogue workbooks contain the Japanese and earlier
English revisions. `Insert.py` reads dialogue from `2_translated/txt`, so
workbook edits must also be carried over to those text files.

Most other JSON files describe layouts and image mappings. Edit the sources
above rather than generated includes or bitmaps. Long dialogue is split into
native pages; adjust image layouts if a full translation does not fit.

## Checks

```
py -3.10 -m unittest discover -s tools/tests
```

Every EBOOT assembly also runs the [delay-slot audit](delay-slot-audit.md).
For rendering changes, check a cold boot of the rebuilt ISO. Emulator save
states retain old executable and texture memory.

The current version and known gaps are listed in [0.9pre](0.9pre.md).
See [format notes](formats.md) for the native resource constraints.
