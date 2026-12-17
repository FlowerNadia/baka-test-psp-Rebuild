extern void *window_slots[32];
extern void window_set_render_depth(void*,void*);
extern void window_noop(void*);
extern void *window_get_state(void*);
extern void window_set_hidden(void*,s32);
void window_slot_set_render_depth(s32 a,void *b){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_set_render_depth(p,b);}
void window_slot_call_noop(s32 a){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)window_noop(p);}
void *window_slot_get_state(s32 a){s32 i=a&255;void*p=window_slots[i];if(p&&i<32)return window_get_state(p);return 0;}
static inline void dispatch(s32 i,s32 b){void*p=window_slots[i];if(p&&i<32)window_set_hidden(p,b);}
void panel_set_hidden(s32 a,s32 b){dispatch(a&255,b&255);}
