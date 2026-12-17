typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 screenshot_state;
extern void *memset(void *, s32, u32);
s32 screenshot_get_state(void) { return screenshot_state.unk0; }
s32 screenshot_get_prompt_visible(void) { return screenshot_state.unk8; }
s32 screenshot_get_overlay_visible(void) { return screenshot_state.unkC; }
void screenshot_clear_state(void) { memset(&screenshot_state,0,0x20); }