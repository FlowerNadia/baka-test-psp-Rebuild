/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 D_08AE57C0;
extern void *memset(void *, s32, u32);
s32 svm_get_outer_lock_type(void) { return D_08AE57C0.unk0; }
s32 screenshot_get_prompt_visible(void) { return D_08AE57C0.unk8; }
s32 screenshot_get_overlay_visible(void) { return D_08AE57C0.unkC; }
void screenshot_clear_state(void) { memset(&D_08AE57C0,0,0x20); }