extern void *window_slots[32];
extern void window_set_render_depth(void*,s32);
extern void window_noop(void*);
extern s32 window_get_state(void*);
extern void window_set_hidden(void*,s32);
void window_slot_set_render_depth(s32 a,s32 b){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_set_render_depth(p,b);}
void window_slot_call_noop(s32 a){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_noop(p);}
s32 window_slot_get_state(s32 a){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)return window_get_state(p);return 0;}
void panel_set_hidden(s32 a,s32 b){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_set_hidden(p,b&255);}
