extern void sprite_set_active_resource(s32);
extern void sprite_draw_tile_at(s32,s32,s16,s16,s32,s32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern struct {u8 pad[0x170]; s32 ptr;} sprite_resource_table;
void extras_gallery_draw_title_row(u8 a,u8 b,s16 x,s16 y,s32 z) {
 s16 xx, yy; s32 i, off;
 if(a<6 && b<20) {
 sprite_set_active_resource(23);
 texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);
 xx=x-1; yy=y-1; off=a*0x120000;
 for(i=0;i<12;i++){sprite_draw_tile_at(0,off,xx,yy,65535,z); i+=0; off+=18; xx+=16;}
 }
}