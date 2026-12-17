/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 pspci_read_outstanding;
extern void *memset(void *, s32, u32);
s32 pspci_is_read_busy(void) { return pspci_read_outstanding.unk0; }
s32 screenshot_get_prompt_visible(void) { return pspci_read_outstanding.unk8; }
s32 screenshot_get_overlay_visible(void) { return pspci_read_outstanding.unkC; }
void screenshot_clear_state(void) { memset(&pspci_read_outstanding,0,0x20); }