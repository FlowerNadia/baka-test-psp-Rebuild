extern struct {char pad[0x650];u8 *p;} sprite_resource_table;
void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_id_at(s32,s16,s16,s32,s32);void blc_entry_draw_at(s32,s16,s16,s32,s32,s32,s32);
void setup_draw_animated_character(u8 id,s16 x,s16 y,s32 color){
s32 n=id,full;s16 xx,yy;s32 tx,ty;
if(n<9 && (color&0xFF000000)){
tx=(s16)(x+50);ty=(s16)(y+118);xx=tx;yy=ty;
sprite_set_active_resource(101);texture_bind_with_offsets(sprite_resource_table.p+12,1,1);
full=65535;sprite_draw_id_at(15,xx,yy,full,color);
blc_entry_draw_at(n,x,y,full,color,0,0);
}}