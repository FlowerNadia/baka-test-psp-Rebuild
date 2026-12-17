/* identical to panel_get_inner_origin (matched), with its names changed by decompdecomp */
extern void *const window_slots[32];extern void window_get_inner_size(void*,s16*,s16*);
void panel_get_inner_size(s32 a,s16*b,s16*c){s32 i=a&255;void *const *p=&window_slots[i];if(*p&&i<32)window_get_inner_size(*p,b,c);}