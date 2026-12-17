typedef union {struct {u16 x,y,w,h;} r;u64 raw;} Rect244;
typedef struct {void*a;Rect244*rect;s32*values;u32 count;} Res244;
extern Res244 sprite_resource_table[];extern s32 sprite_active_resource,sprite_draw_state;extern Rect244 sprite_stretch_descriptor;extern u32 D_089729C4;
void sprite_set_pos_color(s16,s16,u16,s32);void draw_textured_tile(void*,void*,s32,s32);
void sprite_draw_axis_scaled_uv_about_point(u16 id,s32 value,u16 x,u16 y,u16 cx,u16 cy,s32 color,f32 sx,f32 sy){
Res244*p=&sprite_resource_table[sprite_active_resource];
if(id<p->count){s16 dx,dy,tx,ty; s32 v; Rect244 *r=&p->rect[id]; sprite_stretch_descriptor.raw=r->raw;
dx=(s32)((cx-(x+(r->r.w>>1)))*sx);
dy=(s32)((cy-(y+(r->r.h>>1)))*sy);
v=value;
sprite_stretch_descriptor.r.w=(s32)(sprite_stretch_descriptor.r.w*sx);sprite_stretch_descriptor.r.h=(s32)(sprite_stretch_descriptor.r.h*sy);
if(v==-1)v=p->values[id];
sprite_draw_state=v;
tx=dx+(sprite_stretch_descriptor.r.w>>1);ty=dy+(sprite_stretch_descriptor.r.h>>1);
sprite_set_pos_color((s16)(cx-tx),(s16)(cy-ty),65535,color);
draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);
}}