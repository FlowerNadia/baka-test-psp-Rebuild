/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 runtime_exception_frame_head;
extern void *memset(void *, s32, u32);
s32 runtime_exception_get_frame(void) { return runtime_exception_frame_head.unk0; }
s32 screenshot_get_prompt_visible(void) { return runtime_exception_frame_head.unk8; }
s32 screenshot_get_overlay_visible(void) { return runtime_exception_frame_head.unkC; }
void screenshot_clear_state(void) { memset(&runtime_exception_frame_head,0,0x20); }