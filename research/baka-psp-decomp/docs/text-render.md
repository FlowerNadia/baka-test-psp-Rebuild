# Text layout and fonts

Script text is little-endian u16 glyph IDs, not encoded character bytes. For records, relocation and command operands, use [scenario bytecode](script-interpreter.md). Addresses and byte offsets below are hex; cell counts and pixel dimensions are decimal.

## Fit text into the existing layouts

| Path | Limit | Storage or layout constraint |
|---|---|---|
| Dialogue | 22 cells × 3 rows | Explicit FFFE between rows; page command before row four. Source cells are 18px, ordinary screen advance is 16px. |
| Speaker | 6 payload glyphs | Inline at FFF0; optional 0039/003A framing is additional. |
| Sliding caption FF8C | 7 glyphs | Eight u16 temporary slots including FFFF. FF8C 0000 FFFF disables it. |
| Center caption FF42 | 21 glyphs | Native frame has space for the terminator; recovered C needs 22 slots. Details below. |
| Choice | 1..5 eligible rows; 20 drawn cells each | Also ≤31 raw words before FFFF, including markup operands. Original ordinals must remain 0..6 for history. |
| Captured preview | 4 banks, 20 accepted words each | Separate from the visible 22-cell grid. |
| UI block | 32 groups, ≤4 string IDs each | Byte length/width counters: ≤255. Flattened stream must fit 1024 words including separators and FFFF. |

[dialogue_rasterize_glyph](../decomp/src/08886BA0_dialogue_rasterize_glyph.c) writes at `surface + row*0x1200 + column*9`, pitch 512 pixels. [dialogue_draw_grid](../decomp/src/08808B80_dialogue_draw_grid.c) samples only 3×22 cells. It draws from (63,199) plus window offsets, stepping UV by 18. Names draw separately from (69,171), X step 16 and U step 18 (08807710).

The wrap helper at [08886A24](../decomp/src/08886A24_text_wrap_cursor.c) tests column **>** limit after a write. Glyph 23 lands in invisible column 22 before wrapping. That branch adds the quotient to row, sets column to remainder minus one as a byte, and resets row only when > height; the other branch resets at row ≥ height. A fourth explicit row can overwrite row zero. Blits OR pixels, so reused cells can combine letters. Live cursor bytes S+C64/+C65 and shared raster cursor bytes are advanced separately.

FF94 stores a size run at `row*22+column`. There are eight byte entries each at H+104 widths, +10C heights and +114 starts. Valid dimensions are 8..36, default 18 (0880B06C). Default/restore paths derive X=width−2, Y=height+2; FF94's [0880B164](../decomp/src/0880B164_dialogue_set_tile_run_size.c) sets X=width directly. At an empty origin it uses run 0; otherwise first free run 1..7, falling back to 0. The draw loop uses vertical entry zero for every row. Changing tile sizes does not increase the cell count. A 512px pitch holds only 28 whole 18px source cells.

## Speaker and caption limits

[label_copy_glyphs](../decomp/src/08886344_label_copy_glyphs.c) stops copying at 0029 or its cap, but scans through FFFF and returns the full raw count. Six speaker glyphs plus optional framing and FFFF need nine words in the ten-word temporary. Captions use no framing. Their handlers consume n+2 words even when clipping. The separate length helper at 088863E8 ignores the 0029 cutoff, so hidden suffixes can affect box width.

[Seven-glyph C](../decomp/src/08886834_label_rasterize_seven.c) declares `u16 ids[8]`. [21-glyph C](../decomp/src/0888692C_label_rasterize_twenty_one.c) declares `u16 ids[21]`, although the copy also writes FFFF. Recorded target observations place the output at SP at **08886988** and the first saved register, s0, at **SP+0x2C at 08886944**. The 21 glyphs occupy SP+00..29; FFFF fits at SP+2A..2B. This supports the native 21-glyph limit rather than a native stack overwrite. A C reconstruction needs **22 u16 slots**. Raising the cap to 22 would put its terminator over s0 unless the frame changes.

[script_handle_boxed_label21](../decomp/src/0881457C_script_handle_boxed_label21.c) uses width `18*count+20`, X `(480-width)/2`, Y 117, height 38. FF41 fades by 16, waits, then fades out; zero count skips the effect. The timer stores `60+count*glyph_delay` in a byte used as signed, so it can wrap. The copy cap itself is a byte; optional framing with cap 255 also wraps its counter.

Choices use 64 bytes at 08969370 including FFFF ([0880AE84](../decomp/src/0880AE84_choice_render_centered_row.c)). The copy guard tests a fixed measured length <31 and does not increment it while copying: a short-looking label with many controls can overflow. FF4D plus operand and FF4C do not draw. 0056 is omitted from measurement but still drawn. Centering is based on the supplied measurement before the 20-cell draw cap, so overlong labels can start before the row. Choice format and filtering are in [the interpreter guide](script-interpreter.md#choices-and-conditions).

## Surfaces and preview capture

S = dialogue_script_state at 08AEDEB0, H = scenario_session at 08AED0B0. Texture offsets are from `texture_ram_address(0)`, assigned by [scenario_init_buffers](../decomp/src/0881641C_scenario_init_buffers.c).

| S pointer | Texture offset | Use |
|---|---|---|
| +C98 | 00000 | Live page: clear/writeback 0x4800, full clear 0x8000. |
| +C9C / +CA8 / +CAC | 04800 / 05A00 / 06C00 | Speaker / sliding / center caption, 0x1200 each. |
| +C94 | 08000 | Choices, clear/writeback 0x8000. |
| +CA0 / +CA4 | 10000 / 14800 | Indexed body / label. Each next body has 0x8000 stride; body flush is 0x4800. |
| +CB0 / +CB4 / +CB8 / +CBC | 30000 / 38000 / 40000 / 48000 | Additional pages; first three are stack slots 5–7. |

One strip is 18 scanlines ×256 bytes = 0x1200. Three visible rows use 0x3600; the fourth strip in the 0x4800 body clear is not another visible row. Names start at texture V=72. Extending past the body reaches the speaker texture. Cache writeback is at 0880705C or directly in 08806BA8. Stack messages are 84 pixels apart; backlog entries are 92 pixels apart (08808DAC, 08809040).

Capture at 08AD782C has four 0x40-byte banks, gate u16 +100, row byte +102, count byte +103. [text_capture_reset](../decomp/src/08868D7C_text_capture_reset.c) fills the 0x100 bytes with FF and sets gate 3. Append at 08868E00 accepts FFFF or IDs <0D98, at most 20 words per bank. Advancing beyond bank four leaves it full. Choices capture only display rows 0..3. Preview at 08868E64 checks word 20 for FFFF and selects two rows; 08868FE4 uses a 0x3600-byte texture slice. A visible 22-cell row can lose two glyphs in capture.

Shared grid state at 0895B8B0: cursor/limits bytes +00..03, clear size s32 +04, stop PC +08, signed reveal counter +0C, bank +0E, capture +10, indent +11. The counter is timing, not X position. S+2C4/+2D4 hold eight halfword X/Y steps; +2FC holds ten 0x1C-byte label descriptors; +C58/+C5A are window XY; +C64..67 are live cursor/limits. Backlog close (08811864) restores 22×3 and 0x4800.

## Replay

[dialogue_rasterize_page](../decomp/src/08886CE8_dialogue_rasterize_page.c) re-parses script data for backlog and restored pages. Its grammar differs from the live interpreter. Counts below include opcode.

| Word | Replay action |
|---|---|
| FFFF, FFFD, FFFB, FF96 | Stop before this word; save stop PC. FF5E/FF5F also stop and clear indent. |
| FFFE | New row unless next word is FF90; restore indent, advance capture. |
| FF30, FF31, FF68, FF6E | Skip 2 words. **FF68 consumes 3 live.** |
| FF6F | Consume 2 and update bank. |
| FF32, FF33 / FF95 | Skip 3 / 4. |
| FF4D / FF4C | Skip 2 / 1. |
| FFF0 | Parse inline speaker; advance by returned length +2. |
| FF90 | Consume operand; if 1, new row. Scan to first FF8F without nesting or end guard. |
| Other | Treat as glyph; even rejection by the blitter can consume a cell. |

FF94 has no replay case: its operands can become text if reached outside a skipped span. A valid live command sequence is not necessarily a valid replay run. Preserve voice ID and speaker association; backlog playback uses them at 08811E4C. History offsets and read flags are in [script-interpreter.md](script-interpreter.md#history-and-read-flags).

## Replace glyph bitmaps

[allocate_game_resource_buffers](../decomp/src/08819C58_allocate_game_resource_buffers.c) allocates 0x4E800 bytes for the font pointer at 08AEEFE8. Startup places this and two further resource pointers into +0C of three 16-byte records at 08957E94. The live glyph call uses slot 1 at 0893B908. A recorded ROM observation identifies **0893B90C = 0882DD80**. Asset filenames remain unverified.

[font_blit_glyph](../decomp/src/0882DEE4_font_blit_glyph.c) takes ID, source, destination, bank, pitch, size, mode. 0882DD80 fixes size 18 and mode 0. Destination is packed 4bpp; offsets below are bytes from the supplied source pointer.

| Cell size | Mode 0 (2bpp) | Nonzero mode (4bpp) | Blitter |
|---|---|---|---|
| 14 | ID × 0x38 | ID × 0x62 + 2 | 0882D980 |
| 16 | ID × 0x40 | ID × 0x80 | 0882D784 |
| 18 | ID × 0x5C | ID × 0xA2 + 2 | 0882D580 |
| 24 | ID × 0x90 | ID × 0x120 | 0882DB84 |

Mode 0 reads least significant two bits first; first output pixel is the low nibble. An 18px row reads five bytes, using only two pixels from the last: 90 bytes read per 92-byte record. Nonzero samples add bank×3 in mode 0 or bank×5 otherwise; banks ≥5/≥3 fall back to zero. Zero preserves pixels and the blit ORs output, so clear before repainting. Palettes 0893B888/0893B8C8 upload to EDRAM+154000/+154040 at 0882DE50.

The 18px path rejects IDs ≥0D98 **after** optional remapping enabled by 0895A400 (setter 0882DED4). Examples: 0001→0D82, 0029→0D86; some remaps produce rejected 0D98..0D9D. Other sizes lack this guard here. `0xD98*0x5C = 0x4E2A0`; allocation slack does not prove extra glyphs exist.

14px UI text uses slice 9 of the resource pointer at 08AEEFF4, selected through 0888C9D4 and table 08948438 (088577F0, 0885C794). Bindings for 16/24px remain unidentified.

## Encode glyph IDs

[sjis_to_glyph_index](../decomp/src/08884670_sjis_to_glyph_index.c) accepts one numeric code, not a byte stream; failure is FFFF.

| Input | IDs | Mapping |
|---|---|---|
| ASCII 0–9 | 0092–009B | +62 hex |
| ASCII A–Z | 009C–00B5 | +5B hex |
| ASCII a–z | 00B6–00CF | +55 hex |
| Space/punctuation | table 08940D8C | Table index restarts at 20, 3A, 5B, 7B hex. Appearance needs checking. |

A plain grid `Az0` is `9C 00 CF 00 92 00 FF FF`. ID zero consumes a cell; FFFF ends a field.

Double-byte mapping:

- `08884670`: below 8900, uses (start, exclusive end, base ID) u16 triples at 08940D0E. It tests the end without a separate start check; 849F..879C is rejected. From 8940 (ID 0249) through 9872, arithmetic uses 188 slots per lead and skips trail 7F without complete trail validation.
- `088845A4`: at 9873+, searches 24 codes through 0895B8AC for IDs D80..D97. `08884F7C` restores the pointer from 0895B8A8.
- `08884914`: reverse conversion rejects IDs >=D98. ASCII aliases need not round-trip to single bytes.
- `08884AD0/08884B98`: fixed-count SJIS pairs to/from glyphs. Swap word bytes, return 0 on failure, append no terminator. Packed ASCII is not valid pair-loop input.
- `08884D78`: separate lookup using range pairs 08940DCC and (code,value) entries 08940DF4; value encoding unresolved. Its final search can repeat without updating bounds on a miss (08884F08..08884F6C).

NUL-terminated conversion uses separate routines:

- `08884634`: installs slices 10/11 as JIS/Unicode tables at 08AEBA4C/+50.
- `0892BD08/0892BE84`: decode SJIS to packed JIS / encode it.
- `08884A3C`: UTF-8 wrapper with only three destination bytes including NUL. `08884C58` uses 3*count+1 bytes. Capacity includes the terminator; partial output need not be a complete conversion.

## Edit UI string blocks

[text_block_lookup_string](../decomp/src/088574B8_text_block_lookup_string.c) returns `0895B44C[bank][id]`. IDs must be consecutive values below 129 followed by FFFF padding; the string counter stops at the first ID ≥129.

| Block offset | Meaning |
|---|---|
| +03 / +04 / +08 / +09 | u8 group count / s16 alpha / u8 cell size / u8 bank |
| +0A / +0C / +0E / +10 | Separation mode / center flag / box flag / u16 resource ID |
| +14 + 0x14×group | 32 groups: relative +04 four u16 IDs, +0C four bank bytes, +10/+12 s16 local XY. First IDs at object+18. |
| +294 / +296 / +298 / +29A | s16 X step / Y step / origin X / origin Y |

[text_block_build_texture](../decomp/src/088577F0_text_block_build_texture.c) uses the pointer at 08AEEFF0. Its 0x9000-byte clear starts at scratch+40000; metrics use that base, flattened words start at +40800, pixels at +41000. The stream has **0x800 bytes = 1024 words** before overlap. Flattening at 088584BC appends one FFFE per group, another between adjacent strings in mode 1, then final FFFF; original string terminators are excluded. No aggregate capacity bound is passed.

Only 0x8000 bytes remain from pixel staging to the end of that clear. [font_render_to_texture](../decomp/src/08886260_font_render_to_texture.c) checks `width*height/2 ≤ 0x20000` using texture u16 dimensions +1C/+1E; this does not establish scratch capacity. Without a supplied buffer it uses scratch+B8000, 0x20000 bytes. Rasterizer 0888612C handles only FFFE/FFFF, has no wrapping or clipping, and places cells at `((row*pitch+col)*size)>>1`. The block builder chooses 14px slice 9 for size 14, otherwise 18px.

Drawing at 08857E44 uses cell size for centering and boxes even with custom steps. Mode 1 alignment at 08857A20 looks up bank **zero** and counts embedded breaks. Initial V is group index×size: a multiline group can overlap the next group's source rows. Byte length counters at 088574E4/088578FC can wrap above 255.

08885F54 copies without adding FFFF; its 28-byte metrics have max byte +0, row byte +1, 24 lengths from +4. Caller limit narrows to u16. Mode 0 records up to 21 breaks and can omit the trailing segment in metrics while continuing to copy; mode 1 stops at ID ≥D98. Budget the actual output words.

The separate [render_seven_glyph_label_slot](../decomp/src/0885C3D8_render_seven_glyph_label_slot.c) path has a seven-glyph cap, byte source count and 0x2000-byte texture per slot. It stages at scratch+18000; bank 64 is selected only for side 2. This is separate from FF8C.
