/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 adxb_allow_unaligned_header;
extern void *memset(void *, s32, u32);
s32 adxb_get_allow_unaligned_header(void) { return adxb_allow_unaligned_header.unk0; }
s32 screenshot_get_prompt_visible(void) { return adxb_allow_unaligned_header.unk8; }
s32 screenshot_get_overlay_visible(void) { return adxb_allow_unaligned_header.unkC; }
void screenshot_clear_state(void) { memset(&adxb_allow_unaligned_header,0,0x20); }