typedef struct {s32 a,b,c;u32 count;} DrawTable;
extern DrawTable sprite_resource_table[];extern s32 sprite_active_resource;
extern s32 sprite_get_width(u16);extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
void sprite_repeat_horizontal(u16 id,u16 x,u16 y,u16 width,s32 a,s32 b){if(id<sprite_resource_table[sprite_active_resource].count){s16 step=sprite_get_width(id);s16 i=x;s32 end=x+width;for(;i<end;i+=step)sprite_draw_id_at(id,i,(s16)y,a,b);}}