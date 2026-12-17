/* identical to screenshot_get_state (matched), with its names changed by decompdecomp */
typedef struct { s32 unk0, unk4, unk8, unkC; s32 rest[4]; } State0895A458;
extern State0895A458 adxt_default_boundary_sector;
extern void *memset(void *, s32, u32);
s32 adxt_get_default_boundary_sector(void) { return adxt_default_boundary_sector.unk0; }
s32 screenshot_get_prompt_visible(void) { return adxt_default_boundary_sector.unk8; }
s32 screenshot_get_overlay_visible(void) { return adxt_default_boundary_sector.unkC; }
void screenshot_clear_state(void) { memset(&adxt_default_boundary_sector,0,0x20); }