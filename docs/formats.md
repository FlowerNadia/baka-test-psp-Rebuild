# Insertion format notes

## Text and fonts

Trailing spaces in `2_translated/txt` affect encoding. Disable automatic
whitespace trimming when editing these files. Their Git attribute suppresses
trailing-space warnings; it cannot prevent an editor from removing spaces.

`tools/src/text.py` reads workbook records and encodes the prerendered text
used by EBOOT menus. `sc/text_layout.py` and `sc/board_layout.py` measure
scenario text against each renderer's font. Story mode reads advances from
`lt.bin`; board dialogue uses EBOOT's resident font. Board advances are byte
offsets in a 4bpp texture, so
one advance unit represents two pixels.

`lt/story_font.py` rebuilds the Latin story glyphs. `union/latin_raster.py`
uses FreeType's light Latin hinting. The native packed font's
advance byte is byte 91; byte 90 belongs to the original record.

`sc/pagination.py` inserts native FFFB/FFF0 continuations and updates scenario
indices, read flags and saved-message lookups. Backlog rows follow the same
page boundaries. Board bubbles use two rows with 20px spacing.

## Indexed graphics

`union/indexed_texture.py` handles swizzling, chunk decoding, palette matching
and outline masks. Graphics compilers edit index planes in native atlas
cells. Preserve palette identity: several HUD planes share pixels but use
different CLUTs, and a white-looking palette index can be colored in another
screen. Keep these assets indexed for insertion.

Each compressed plane has a chunk-offset table, gzip chunks with 16-byte
headers, sector padding and a separate 16-byte resource checksum. Reserve
the checksum before aligning the resource to 2048 bytes. Otherwise an
already-aligned compressed stream loses its gzip trailer. Repacking updates
EBOOT's palette/pixel pointers and archive sector tables when sizes change.
Shared pixel planes accept only one consistent edit across their palettes.

The graphics entry point is `union/union_cgs_insert.py`. Most text generators
sit beside it; the resource number and image index select the native layout.
Resource groups:

| Resources | Content |
| --- | --- |
| 1072-1074 | Prologue rule panels and classroom blackboard |
| 1103-1104 | Fiction disclaimer and startup warning |
| 1147, 1149 | Title screen and options |
| 1152 | Character/model viewer |
| 1157-1158 | Selection, profiles, map legend and rankings |
| 1160 | Board HUD, menus, equipment labels and event banners |
| 1161 | Battle names and callouts |
| 1163 | Card faces |

Leave sampling gutters around atlas cells. Banner slices need their native
source and draw strides for animation.
The mandarin carton is restored from the original resource by `original_art.py`.

## Resident menus and PSP utilities

`pr/resident_ui.py` and the other `pr` generators rebuild resident UI text.
`pr/modal_ui.py` covers the 50 native modal recipes described by
`scripts/native_dialogs.json`, including image-fragment and callback text.
Sale, viewer and result menus have separate layouts and objects.
To dump the original viewer labels and their metadata:

```
py -3.10 -m tools.src.union.viewer_labels dump
```

The PSP's own UTF-8 message utility is a different path.
`eboot/psp_messages.py` patches 14 dialog strings and six save/install SFO
text fields. Their source configurations check original
executable hashes, Japanese strings, pointers, capacities and format arguments.
Translations are NUL-terminated in their original storage.

## Movies and version

See the [movie README](../tools/src/movie/README.md) for text sources,
commands and container details.

`scripts/patch_version.json` supplies the title badge and PSP game-title
metadata. The badge occupies a reserved resident-atlas cell at (0,176),
64x16, and is drawn at screen (406,8) by the title footer call. Only
`PARAM.SFO`'s `TITLE` field is changed; disc and save IDs remain original.

The older single-line selection-name helper is still emitted in
`selection_names.inc` because removing its allocation would move later PR
code. Its Python generator is no longer used. Keep emitted data placement
stable when an exact ROM match is required.
