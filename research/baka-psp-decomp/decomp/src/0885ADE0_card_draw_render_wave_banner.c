extern void sprite_set_active_resource(s32);
extern void sprite_draw_tile_at(s32,void*,s16,s32,u32,u32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern s32 sprite_resource_table;
extern u8 D_013200E4;
void card_draw_render_wave_banner(s32 p, u32 mask){s32 color=-1;u8*q=&D_013200E4;s16 y=136;s32 i;sprite_set_active_resource(74);texture_bind_with_offsets(*(s32*)((u8*)&sprite_resource_table+0x4a0)+12,0,0);i=0;mask=65535U;do{sprite_draw_tile_at(289,q,(s16)(y+*(s16*)(p+0x580)),198,mask,color);y+=28;i++;q+=40;p+=12;}while(i<7);}