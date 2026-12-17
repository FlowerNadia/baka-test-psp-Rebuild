# Save format

One PSP save directory contains two secure files and 100 game slots. Offsets below describe the **decrypted image**, little-endian throughout; they are not offsets into the encrypted Memory Stick files. No raw save dump or hardware round-trip was used for this layout.

## Locating a slot

`B = *(u8 **)(0x08B101B8 + 8)`. The combined image is 0x74800 bytes.

| Region | Offset from B | Offset in file | Bytes |
|---|---:|---:|---:|
| SYSTEM.BIN | 0 | 0 | 0x2000 |
| SAVE.BIN | 0x2000 | 0 | 0x72800 |
| Summary i (0-99) | 0x2000 + i * 0x50 | i * 0x50 | 0x50 |
| Unresolved gap | 0x3F40 | 0x1F40 | 0xC0 |
| Payload i (0-99) | 0x4000 + i * 0x1200 | 0x2000 + i * 0x1200 | 0x1200 |

[0886BA10 slot writer](../decomp/src/0886BA10_save_pack_selected_slot.c) copies 0xDFC session bytes from 08AED0B0 into the payload, then its first 0x3C bytes into the summary. Preserve bytes outside those copies when editing an existing slot. Empty slots start with s32 -1 in both records and still have valid checksums; [0886B930](../decomp/src/0886B930_save_reset_image.c) initializes them.

## SYSTEM.BIN: progress and options

| Offset | Contents |
|---|---|
| 0x0000-15EF | Progress merged by bytewise OR; individual meanings incomplete. Nine ending flags start at 0x15D8; 0x15E4 is indexed by result ID. |
| 0x11A0 | Read/skip bitset: **925 flags**, not 925 bytes. |
| 0x15F0 / 15F1 | Settings merge replaces the first byte, ORs the second. |
| 0x15F2 / 15F3 | Page base (0, 10, ..., 90) / cursor within page (0-9). |
| 0x15F4-161B | 40 option bytes; 0x15FC also records installed mode. |
| 0x161C-162F | Included in live copy, outside selective merge. |
| 0x1630-1FFD | Checksummed, no live copy identified. |
| 0x1FFE | u16 checksum of bytes 0-1FFD. |

[0881A5DC](../decomp/src/0881A5DC_scenario_read_flag_index.c) maps scenario/local IDs through 0x0C-byte records at 08931090 (count at +2) to a read flag; invalid sentinel is 0x039D (925). Test/mark paths are 0881A65C / 0881A6EC. Renumbering messages can change read/skip and ending unlocks even when text loads correctly.

[0886C004 merge](../decomp/src/0886C004_save_merge_system_data.c) always ORs progress; cursor copying requires both option and cursor switches. Packing at 0886B968 merges into a valid system block, but copies 0x1630 live bytes when the block is invalid. A fresh image and an existing valid save can therefore retain different bytes.

## Summary and session fields

Offsets are relative to the relevant record. The first 0x3C bytes are shared.

| Offset | Field |
|---|---|
| 0x00 | s32 -1 means empty; no unique slot ID established. |
| 0x08 | u32 elapsed ticks: 216000/hour, 3600/minute; display caps at 99:59. |
| 0x0C / 0D | u8 detail selectors; display requires <20 / <2. |
| 0x0E | u8 resume mode; 0886BEFC branches on 3 and 19. |
| 0x1C / 1E / 20 | u16 local year / month / day. |
| 0x2C / 2D / 2E | Detail variant / portrait (255 special) / alternate detail flag. |
| Summary 0x3C | u16 writer status 1. RAM cache substitutes 0 empty, 1 valid, 2 damaged. |
| Summary 0x3E-4B | Unresolved, checksummed. |
| Summary 0x4C / 4E | u16 payload checksum mirror / summary checksum over bytes 0-4D. |
| Payload 0x3C bit 0 | Local flag; unrelated to summary status at the same offset. |
| Payload 0x4C-5B | Eight signed 16-bit script registers. |
| Payload 0x144-149 | Message stack state. |
| Payload 0x5E4 | 40 saved records, stride 12. |
| Payload 0x7D4-7F3 / 7F4 | Sixteen u16 script label IDs / s32 stack depth (limit 16). |
| Payload 0x804 | Signed 16-bit stat table. |
| Payload 0xDFC-11FD | Outside session copy, still checksummed. |
| Payload 0x11FE | u16 checksum over bytes 0-11FD. |

Script label IDs and saved call/return state must remain compatible when scripts move. A correct summary alone does not establish that a slot can resume.

## Updating checksums

[0886B7A4](../decomp/src/0886B7A4_save_checksum16.c): start at 0x5555, add unsigned bytes modulo 65536, then rotate the resulting u16 left by four **once**. Store LE16. Seal the payload, copy that checksum to summary+0x4C, then seal the summary. Seal SYSTEM.BIN separately. PSP secure-file integrity is another layer.

Initializer-derived test vector (not a console dump): zero records with four leading FF bytes give payload checksum 0x9515; summary's final four bytes become `15 95 B5 9F`.

## Compatibility traps

- Keep both exact file sizes, game ID at 0893F750, directory suffix at 0893F75C, filenames at 0893F2F4 / 0893F300, and the distinct 16-byte key sources at 0893F2D4 / 0893F2E4. The apparent ID argument at 0886E930 does not select another directory.
- The 8000-byte summary cache at 08B10A30 rewrites status+0x3C and can invalidate its copied checksums. Do not serialize it as SAVE.BIN. Cursor validation at 0886BD88 checks each signed byte against 0-99, not page alignment or their sum.
- [0886BC20 selected-slot restore](../decomp/src/0886BC20_save_restore_selected_slot.c) checks system and payload sums, the checksum mirror, and nonempty payload. Summary integrity is handled earlier in the cache. [0886C2FC first-slot restore](../decomp/src/0886C2FC_save_restore_first_slot_if_requested.c) has fewer checks; caller context matters.
- Saving writes SYSTEM.BIN before SAVE.BIN as separate operations (08868708). In save mode, a failed SAVE.BIN read can initialize empty slots (088684E4). These branches matter when diagnosing missing or mismatched files.

## RAM snapshots

PSP browser labels use the [UTF-8 utility strings](ui-menus.md#psp-utility-strings-utf-8--nul); in-game slot labels are sprites. The save SFO initializer sets +0x500 to 5.

Snapshots are separate RAM records, not persistent slots: two banks, three selected slots each, four strides allocated. State at `08AD082C + bank*0x3800 + slot*0xE00`; valid byte +0xDFD is 1, checksum +0xDFE covers 0xDFC bytes (08868B80 / 08868BE0). Staging is 08ACFA2C. No preview-bank copy into either secure file was identified.

Captured text at `08AD794C + bank*0x480 + slot*0x120` (staging 08AD782C) has four rows of 32 u16 glyph IDs, then state+0x100, row+0x102, count+0x103, mode+0x104. [Capture and preview rendering](text-render.md#surfaces-and-preview-capture) use a separate limit of 20 accepted words per row.
