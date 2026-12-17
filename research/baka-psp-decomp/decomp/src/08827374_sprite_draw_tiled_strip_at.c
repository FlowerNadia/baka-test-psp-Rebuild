typedef struct {s32 a,b,c;u32 count;} DrawTable;
extern DrawTable sprite_resource_table[];extern s32 sprite_active_resource;
extern s32 sprite_get_width(u16);extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
extern void sprite_repeat_horizontal(u16,u16,u16,u16,s32,s32);
void sprite_draw_tiled_strip_at(u16 id,u16 x,u16 y,u16 width,s32 a,s32 b){
s32 base=id; u32 end=base+2;
if(end<sprite_resource_table[sprite_active_resource].count){
u16 drawid=base; sprite_draw_id_at(drawid,(s16)x,(s16)y,a,b);
s16 step=sprite_get_width(drawid);
sprite_repeat_horizontal(base+1,x+step,y,width,a,b);
s16 offset=step+width; sprite_draw_id_at(end,(s16)(x+offset),(s16)y,a,b);
}}