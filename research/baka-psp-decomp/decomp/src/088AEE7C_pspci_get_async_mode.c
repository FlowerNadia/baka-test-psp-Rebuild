/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 pspci_async_enabled;
extern void *memset(void *, s32, u32);
s32 pspci_get_async_mode(void) { return pspci_async_enabled.unk0; }
s32 screenshot_get_prompt_visible(void) { return pspci_async_enabled.unk8; }
s32 screenshot_get_overlay_visible(void) { return pspci_async_enabled.unkC; }
void screenshot_clear_state(void) { memset(&pspci_async_enabled,0,0x20); }