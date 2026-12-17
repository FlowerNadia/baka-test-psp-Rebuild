/* identical to screenshot_get_prompt_visible (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 text_grid_state;
extern void *memset(void *, s32, u32);
s32 screenshot_get_state(void) { return text_grid_state.unk0; }
s32 text_get_stop_pointer(void) { return text_grid_state.unk8; }
s32 screenshot_get_overlay_visible(void) { return text_grid_state.unkC; }
void screenshot_clear_state(void) { memset(&text_grid_state,0,0x20); }