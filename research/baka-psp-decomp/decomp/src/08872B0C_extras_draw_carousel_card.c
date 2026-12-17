extern u8 *sprite_resource_table[];
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_centered_scale(u16,u16,u16,u16,s32,f32);
extern void sprite_draw_id_uv_offset_at(u16,s32,s16,s16,u16,s32);
void extras_draw_carousel_card(s32 text,u16 id,u8 kind,s16 x,s16 y,s16 offset,s32 color,f32 alpha){
sprite_set_active_resource(24);
texture_bind_with_offsets(sprite_resource_table[0x180/4]+12,0,0);
sprite_draw_centered_scale(id,x,y,65535,color,alpha);
sprite_set_active_resource(25);
texture_bind_with_offsets(sprite_resource_table[0x190/4]+12,0,0);
sprite_draw_centered_scale(kind+43,x+3,y+4,65535,color,alpha);
sprite_set_active_resource(24);
texture_bind_with_offsets(sprite_resource_table[0x180/4]+12,0,0);
sprite_draw_id_uv_offset_at(kind+6,text,x+20,y+offset+72,65535,color);
}