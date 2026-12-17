extern u32 sprite_resource_table[];extern u8 extras_gallery_owned_counts[];
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(u32,s32,s32);
extern void sprite_draw_id_at(s32,s16,s16,s32,u32);
extern void sprite_draw_tile_at(s32,s32,s16,s16,s32,u32);
void extras_gallery_draw_thumbnail(u8 id,s16 x,s16 y,u32 color){
if(id<20){
if(extras_gallery_owned_counts[id]>0){
sprite_set_active_resource(0x22);texture_bind_with_offsets(sprite_resource_table[0x220/4]+12,0,0);
sprite_draw_tile_at(0,(id%6)*80+(id/6)*0x300000,x,y,65535,color);
}else{
sprite_set_active_resource(0x1A);texture_bind_with_offsets(sprite_resource_table[0x1A0/4]+12,0,0);
sprite_draw_id_at(0x35,x,y,65535,color);
}
}
}