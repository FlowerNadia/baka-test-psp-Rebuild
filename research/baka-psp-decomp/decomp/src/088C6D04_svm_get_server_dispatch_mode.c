/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 svm_server_dispatch_mode;
extern void *memset(void *, s32, u32);
s32 svm_get_server_dispatch_mode(void) { return svm_server_dispatch_mode.unk0; }
s32 screenshot_get_prompt_visible(void) { return svm_server_dispatch_mode.unk8; }
s32 screenshot_get_overlay_visible(void) { return svm_server_dispatch_mode.unkC; }
void screenshot_clear_state(void) { memset(&svm_server_dispatch_mode,0,0x20); }