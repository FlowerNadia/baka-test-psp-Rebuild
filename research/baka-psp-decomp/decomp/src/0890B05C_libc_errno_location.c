/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 libc_default_reent;
extern void *memset(void *, s32, u32);
s32 libc_errno_location(void) { return libc_default_reent.unk0; }
s32 screenshot_get_prompt_visible(void) { return libc_default_reent.unk8; }
s32 screenshot_get_overlay_visible(void) { return libc_default_reent.unkC; }
void screenshot_clear_state(void) { memset(&libc_default_reent,0,0x20); }