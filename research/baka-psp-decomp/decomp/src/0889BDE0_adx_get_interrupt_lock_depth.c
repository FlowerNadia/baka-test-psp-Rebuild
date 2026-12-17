/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 adx_interrupt_lock_depth;
extern void *memset(void *, s32, u32);
s32 adx_get_interrupt_lock_depth(void) { return adx_interrupt_lock_depth.unk0; }
s32 screenshot_get_prompt_visible(void) { return adx_interrupt_lock_depth.unk8; }
s32 screenshot_get_overlay_visible(void) { return adx_interrupt_lock_depth.unkC; }
void screenshot_clear_state(void) { memset(&adx_interrupt_lock_depth,0,0x20); }