# Game code and notes

Recovered C for the Japanese NPJH-50680 v1.01 executable. Files in
`decomp/src` are named by address and symbol; shared types are in
`decomp/header.h`. Use `decomp/functions.tsv` to look up addresses and recorded
match states, and `decomp/compiler_ranges.json` for compiler assignments.

See the [decompilation README](decomp/README.md) for its AI assistance and
known quality problems.

These are the original game's addresses, before the translation's relocations.
The translation build does not compile this source. The matching harness is
not included; match states are imported records that have not been reproduced
here. They do not establish safe C: the [21-glyph caption temporary](docs/text-render.md#speaker-and-caption-limits)
needs an extra terminator slot when reusing the reconstruction.

- [Scenario bytecode](docs/script-interpreter.md): records, opcodes and relocation.
- [Text rendering](docs/text-render.md): fonts, buffers and display limits.
- [Files and archives](docs/file-archive.md): containers, compression and checksums.
- [Save data](docs/save-data.md): system flags, slots and snapshots.
- [Menus and strings](docs/ui-menus.md): text banks, prompts and UI data.
- [Scenes and resources](docs/scene-main.md): entrypoints and game state.
