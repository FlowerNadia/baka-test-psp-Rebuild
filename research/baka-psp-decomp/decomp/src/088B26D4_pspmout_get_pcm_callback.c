/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 pspmout_pcm_callback;
extern void *memset(void *, s32, u32);
s32 pspmout_get_pcm_callback(void) { return pspmout_pcm_callback.unk0; }
s32 screenshot_get_prompt_visible(void) { return pspmout_pcm_callback.unk8; }
s32 screenshot_get_overlay_visible(void) { return pspmout_pcm_callback.unkC; }
void screenshot_clear_state(void) { memset(&pspmout_pcm_callback,0,0x20); }