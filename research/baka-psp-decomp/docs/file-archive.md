# Archives and resources

The disc-size tables describe the clean Japanese ISO, SHA-256 `bd2013b649cf2f964abbc96e0d6c086b30cf29ae401d83ae24eb50d8116aad9a`. Addresses are PSP runtime addresses; file offsets are bytes. LE/BE mean little-/big-endian.

## Find the data

Paths are relative to `PSP_GAME/USRDIR/DATA/`. Members are selected by numeric ID. The patched ISO differs: sc.cpk is 1,466,368 bytes, union.cpk 74,280,960, pr.bin 743,424. Use the stock layouts below as a reference, not patched file-size limits.

| File | Bytes | Contents |
|---|---:|---|
| sc.cpk | 1,163,264 | 85 scripts (0-84); 2,755 indexed dialogue records in 0-83. |
| union.cpk | 74,426,368 | 1,190 members: audio 0-999, graphics/models/placeholders 1000-1189. |
| vo.cpk | 97,326,147 | 2,755 mono 22,050 Hz voice streams. |
| lt.bin | 321,536 | Glyph bitmaps, padding, game checksum. |
| pr.bin | 677,888 | Resident resources, including indexed gzip groups, game checksum. |
| se.acx | 860,160 | 38-entry sound bank, padding, game checksum. |
| MOV_PR.pmf / ed.pmf / op.pmf | 1,421,312 / 13,012,992 / 20,672,512 | PSMF movies. |
| ICON0.PNG / PIC1.PNG | 19,948 / 165,628 | Also concatenated in union 1154. |

## Repack a CPK

All three use version 7 revision 1, alignment 0x800, mode/EID/Codec 0, ITOC only (no named TOC, ETOC or GTOC). IDs are dense from zero. **FileSize equals ExtractSize for every member**: the observed CPK members are not CRILAYLA-compressed. Gzip inside a member is a separate layer.

| Archive | ITOC offset | Packet bytes | DataL / DataH rows | ContentOffset | Sum of stored sizes |
|---|---:|---:|---:|---:|---:|
| sc.cpk | 0x800 | 832 | 85 / 0 | 0x1000 | 1,159,168 |
| union.cpk | 0x800 | 7,984 | 1,060 / 130 | 0x2800 | 73,418,687 |
| vo.cpk | 0x800 | 17,488 | 2,597 / 158 | 0x5000 | 94,489,942 |

Packet prefix: `CPK ` or `ITOC` at +0, zero bytes +4..7 here, LE64 payload length at +8, payload at +0x10. The game reads only the low length word (088F4E18); header packet must fit in 0x800 (088F80D4). Header payload is 0x2A0 bytes. Byte +4 == 0 requests XOR decoding: start key 0x655F, XOR each byte with its low byte, multiply key by 0x4115, repeat. Reset per outer packet; nested tables are already covered by that pass. [088F8630](../decomp/src/088F8630_cpk_xor_table.c).

Decoded payload starts with `@UTF`. Its integers are **BE**, unrelated to dialogue encoding.

| @UTF offset | Field |
|---|---|
| 0 / 4 | Magic / u32 size excluding first eight bytes. |
| 8 / 0xA | Two separately read bytes / u16 row offset. Stock tables also permit reading +8 as a BE32 offset; the runtime reader uses +0xA. |
| 0xC / 0x10 | u32 string / blob pool offsets. |
| 0x14 | u32 table-name reference into string pool. |
| 0x18 / 1A / 1C | u16 column count / u16 row stride / u32 row count. |
| 0x20 onward | Column flag, name reference, optional typed constant. |

Row/string/blob area offsets count from **@UTF+8**; string and blob references count from their respective pools. Flag low nibble is type; bits 0x10/0x20/0x40 add a name/default/per-row field. Stock high nibbles 1/3/5 mean no row bytes/constant/per-row. Types 2/4/6 are u16/u32/u64, A a u32 string reference, B a u32 blob offset plus length. Strings here are NUL-terminated ASCII. Reader entrypoint: 088FC16C; serialized header reader: 088FCC68.

- Read row 0 of `CpkHeader`: ContentOffset, ItocOffset/Size, Files, Align, ContentSize, EnabledPackedSize, EnabledDataSize. Header FileSize has no stored row value here; ContentSize can include trailing alignment beyond the actual last byte.
- `CpkItocInfo` has a 24-byte row: FilesL, FilesH, DataL, DataH. The blobs are nested @UTF tables. `CpkItocL` rows: BE u16 ID, u16 FileSize, u16 ExtractSize. `CpkItocH`: BE u16 ID, u32 FileSize, u32 ExtractSize. sc's empty high table has zero row stride. [088F58BC parser](../decomp/src/088F58BC_cpk_parse_itoc.c).
- Merge both tables by **ascending ID**, starting at ContentOffset. Advance by `align(FileSize, 0x800)`. There is no physical offset column; the low/high tables share one stream. The last member ends exactly at each stock archive's actual file length. Preserve that final-padding policy.
- Growth beyond 65535 bytes moves an entry to DataH. Update counts, nested blob sizes/offsets, packet lengths, content placement and totals. Table reads round up to 32 bytes (088EC58C); retain accessible padding. Parser work is another limit (088EC2DC), not just serialized index size. Reapply XOR last.

Optional CRI table checks use u32 `h = 769*h + byte` over decoded bytes after the packet prefix, then complement h (or 0xFFFFFFFE if h == 0). TOC/ITOC/GTOC seeds: DEADBEEF/BEEFDEAD/00BEEF00 (088F8420). The observed headers and entries omit CRC values. These are separate from the game checksum below.

No CRILAYLA-compressed members were found. The library decoder is at [088F988C](../decomp/src/088F988C_crilayla_decompress.c); its caller at 088F40AC checks capacity and exact output size.

## Game trailer and read sizes

[0882B1D0](../decomp/src/0882B1D0_asset_verify_dual_checksum.c) checks the last 16 bytes as two **LE64 sums**. Initialize both lanes to `0x1111111111111111`; for each preceding 16-byte block, add its first/second LE64 word to lane 0/1 modulo 2^64. Padding participates. Recalculate after all other changes.

This trailer was verified for all 85 scripts, union 1000-1189, lt.bin, pr.bin and se.acx; it was not established for standalone audio. Script 0's trailer is `25 0E 62 1F 35 F3 B0 34 BC 82 07 0D 07 2F B2 35`. Union 1148/1156 contain 0x7F0 zero bytes plus sixteen 0x11 bytes.

A valid archive index does not fix a stale executable read size:

- [0882C9AC routing](../decomp/src/0882C9AC_asset_start_read.c): logical groups 0-9 use member `(base + index) & 0xFFFF`, slot `min(group,2)`, capacity `count*0x800`. Group 1 matches sc; slot 2 matches union; slot 0 is consistent with vo. Literal startup table was not read.
- Union bases inferred from structure/order/counts: group 4 = 1000, 6 = 1147, 7 = 1173, 8 = 1179, 9 = 1188. Groups 10-12 use sector capacities but **byte offsets**; 13+ pass both count and offset as **bytes**.
- Scenario reader 0888CF84 takes sectors from `u16(08948F40 + 4*id + 2)`. Growing a script requires that table as well as CPK sizes. Checked reads at 0888CE88 verify `count*0x800` through an indirect callback; the direct checksum pointer assignment was not recovered.
- Allocations at 08819C58: font 0x4E800, resident 0xA5800, sound 0xD2000, scenario 0x1B000, shared scratch 0xD8000. The scenario allocation alone is not a safe growth limit: replay uses scratch+0x10000 and script base scratch+0x12000. Slice loaders also share state at 0895C38C.

## Scenario member layout

Let F = member start, N = member bytes, H = F+0x80, B = F+0x2000. Values are LE. Stock sizes: 0x3000 (59 members), 0x4000 (24), 0x5000 (IDs 0 and 73).

| Offset from F | Contents |
|---|---|
| 0 | u32 cumulative preceding dialogue count for IDs 0-83; zero padding through 0x7F. ID 84 instead starts with `voice_not_exist` plus NUL (16 bytes). |
| 0x80 / 84 | u32 first-table offset relative to H (0x10) / dialogue count C (max 99, zero for ID 84). |
| 0x88 / 8C | u32 second-table offset relative to H (`align16(0x10+4*C)`) / second count (zero here). |
| 0x90 | C u32 offsets **relative to B**, used for indexed dialogue/history. Space after the tables up to B is zero here. |
| 0x2000 | Script entry displacements relative to B. First word is 4 for 0-73 and 84; 0x154 for 74-83, which each have 85 in-range entries. |
| B + entry | u16 commands, operands, glyph IDs. |
| N-16 | Two LE64 game sums. |

Do not confuse the H directory with B's script-entry table: 088042F0 uses the latter, 08811984 uses the former for history. Runtime setup: [08804CF0](../decomp/src/08804CF0_dialogue_init_script_state.c).

Example: script 0 at archive 0x1000, size 0x5000, count 99. First directory word +0x90 is 0x6E; archive 0x306E contains `FFF0 0000 0B29 0D55 07BC 03B7 FFFF`, then text. Next record is B+0xCC. Gaps can contain executable commands.

Indexed records begin `FFF0, local_index, speaker glyphs, FFFF`; observed bodies have 1-3 lines ending FFFE, then FFFB (2193 cases) or FFFD (562). This is not a complete opcode grammar. Renderer 08886CE8 also consumes command arguments. Text words are glyph IDs, not ASCII/SJIS/UTF-16 code points (conversion: 08884670 / 08884914). Voice candidate = `LE32(F)+local_index`, covering IDs 0-2754; 0885B80C's marker check/low-halfword voice base supports the mapping, but every playback association was not tested.

Moving dialogue can require H entries, B entries and script branches to move together. Keep local IDs and ordering stable for voices, history and [save read flags](save-data.md#systembin-progress-and-options). Stock dialogue is 22 cells by 3 rows; larger members do not change that limit.

## Repaint resources

### Gzip slice groups

Table T: LE32 count (game uses low byte), then LE32 offsets relative to T. Preserve the extra offset after the last slice, apparently a padded-end marker. Wrapper W: LE32 expanded capacity, 12 reserved zero bytes, then gzip at +0x10. Slice output is `dst + i*stride`; packed lengths and expanded strides are independent.

Union has 1638 inflated streams in 179 members; two other gzip-magic hits failed inflation. pr.bin tables at 0x18000/19000/1C000/31000/31800 expand to 0x4000/C000/10000/2000/2000. Union 1000 example: table +0x1800 = `4, 20, 38C0, 7AD0, B780, E300` (hex after count); first wrapper +0x1820, gzip +0x1830, output 0x8800.

08831B2C passes W's capacity and W+0x10 to 089242BC. The inflater checks ISIZE but only copies the stored CRC; no CRC recomputation is visible, and the game wrapper discards its return. Rebuild valid CRC32/ISIZE anyway. FEXTRA parsing advances XLEN from the length field itself (08924394); flags-zero gzip avoids that path.

- Group 4 / union 1000-1146: table follows palette plus 0x1400. Descriptor stride 0x30 at 0895C26C: expanded bytes +0, slice stride +4, palette kind u16+0x24. Kind 0 has no palette, 32 uses 0x400 bytes, other nonzero kinds use 0x40 (0888DCF0).
- Paletted loader 0888D9C8 has 0x50000 staging bytes, copies a 0x400 prefix, then expands slices. Resident groups use offsets at 08948438 (0888C778). Recompression must update offsets to subsequent wrappers/groups without exceeding expanded capacities.
- BLC / union 1179-1187: preserve 0x400 palette, then expand at stride 0x8800; staging is 0x10000 (08822684). Decoded `BLC\0`: LE32 count+4, first array+8 = 0x20, second area+0xC = 0x20+count*0x30. +0x10/14 resemble width/height; +0x18 size/stride remains uncertain, not derivable from dimensions alone.

### GIM and GMO chunks

Union 1173-1178 are GIM (`MIG.00.1PSP\0`, 16-byte header). Chunks: LE u16 type+0, reserved+2, u32 span+4, first-child displacement+8, payload displacement+0xC. Leaf child displacement equals span; sibling advances by span. Chunk span excludes game trailer/padding. Types 2/3/4/5/255 = root/picture/image/palette/metadata. Loader copies image/palette/animation bytes from payload displacement to traversal displacement; preserve both.

[08927C38](../decomp/src/08927C38_gim_texture_load_picture.c) uses resource headers: u16 header size+0, format+4, storage flags+6, width/height+8/A, bpp+C, alignment+E/10; u32 table/data/total-size at +18/1C/20; level mode/count +28/2A, frame mode/count +2C/2E. Table offsets are resource-relative and become pointers at load. Image bounds are <=512 each, palette width <=256; keep nonzero frame counts and frame/level ordering. Ordinary rows align to 16 bytes, swizzled heights to 8 rows; formats >=8 use 4-byte/4-row alignment and clear swizzle. **Keep palettes single-level unless allocation is checked**: [0892B8BC](../decomp/src/0892B8BC_image_allocate_palette.c) allocates stride*frames while filling levels*frames pointers.

Union 1188-1189 are GMO (`OMG.00.1PSP\0`), root at +0x10 (0891CABC). Chunk u16 type+0 has high bit for short leaf, u16 header length+2, u32 span+4. Normal chunks add child displacement+8 and data-end displacement+C; data starts at header length. Short leaves start data+8 and have no children. Siblings advance by span. 08913CAC loads chunks; embedded model textures are under type 0x0A, children 0x12 metadata and 0x13 length-prefixed data (0891A080). Texture changes must preserve UVs and material assignment.

TIM2/BMP/TGA readers exist at 0892AF14/08929DAC/0892A958; no standalone files in these formats were found in DATA.

### Font, sound and movies

`lt.bin` has 3480 18-pixel glyph slots (0x4E2A0 bytes) before padding and the trailer. See [glyph bitmaps](text-render.md#replace-glyph-bitmaps) for record layout, palettes and remapping.

`se.acx`: BE32 zero, BE32 count 38, then BE32 absolute offset/length pairs. First stream +0x138, length 0x30E2; later starts round preceding end to four bytes. ADX header: BE16 magic 8000, BE16+2 payload-start-minus-four, bytes +4 encoding/+5 block bytes/+6 bits/+7 channels, BE32+8 rate/+C sample count. Type 3 uses 18-byte, 4-bit blocks (32 samples/channel). Union 0-32: ten stereo 44100 Hz and 23 mono 22050 Hz type 3. Union 33-999 and all vo use mono 22050 Hz type **0x11**, routed through AHX (088BE29C); do not decode as ordinary ADX.

PMF: `PSMF0015`, BE32+8 stream start 0x800, BE32+C stream length = file bytes-0x800. No separate subtitle format established. Union 1154 contains ICON0.PNG then PIC1.PNG at +19948, padding, game checksum; parse each PNG through IEND with its own BE chunk lengths/CRCs.

## Installed copies and duplicate assets

`PSP_GAME/INSDIR/0000.DNS` is 75,589,424 bytes, starts `00 50 47 44` then LE32 1, 1. Inner contents remain unknown. A UMD edit need not replace an existing installation.

0886AB90 checks SFO presence and the expected size at manifest 0893EE78+0x14; filename starts at +4, literal name not established. Installed mode is system-save+0x15FC; runtime+0x49 gates the probe at 0886AF8C. Binding at 0886AD60 falls back to archive on installed failure. Paths use 64-byte buffers.

If an older asset still wins, inspect binding selection before repacking again. 088E3FCC puts higher signed priorities first; reinsertion precedes equal priorities, so resetting a priority can change duplicate lookup order. Lookup traverses each node and its children before its next sibling (088E88E8). These are runtime bindings, not CPK file offsets.
