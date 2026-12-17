/* identical to window_slot_set_render_depth (matched), with its names changed by decompdecomp */
extern void *const window_slots[32];extern void window_set_uv_bank(void*,s32);
void panel_set_draw_offset_index(s32 a,s32 b){s32 i=a&255;void *const *p=&window_slots[i];if(*p&&i<32)window_set_uv_bank(*p,b);}