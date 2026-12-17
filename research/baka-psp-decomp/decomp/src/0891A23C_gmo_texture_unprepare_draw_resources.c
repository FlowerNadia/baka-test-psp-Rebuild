extern void gim_texture_discard_draw_data(s32,s32);
void gmo_texture_unprepare_draw_resources(void*p,s32 f){s32 x=__builtin_allegrex_ext(f,1,1);if(f&8)x|=2;if(p)gim_texture_discard_draw_data(*(s32*)((u8*)p+16),x);}
