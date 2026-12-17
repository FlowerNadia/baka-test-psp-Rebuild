typedef struct {u8 *p; u32 pad[3];} DrawRec;
extern DrawRec sprite_resource_table[];
void sprite_set_active_resource(s32); void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_id_at(s32,s16,s16,s32,s32);
void sprite_draw_tile_at(s32,s32,s16,s16,s32,s32);
s32 character_frame_packed_uv(s32);
void setup_draw_character_sprite(u16 id,u8 n,s16 x,s16 y,s32 color){
s32 i=id,j=n,full; s16 xx,yy; s32 tx,ty;
if(i<113 && j<9 && (color&0xFF000000)){
tx=(s16)(x+14);ty=(s16)(y+90);xx=tx;yy=ty;
sprite_set_active_resource(101);texture_bind_with_offsets(sprite_resource_table[101].p+12,1,1);
full=65535;sprite_draw_id_at(15,xx,yy,full,color);
sprite_set_active_resource(i);texture_bind_with_offsets(sprite_resource_table[i].p+12,1,1);
sprite_draw_tile_at(146,character_frame_packed_uv(j),x,y,full,color);
}}