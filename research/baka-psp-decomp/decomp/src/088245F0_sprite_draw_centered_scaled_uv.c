typedef union {struct {u16 x,y,w,h;} r;u64 raw;} Rect245;
typedef struct {void*a;Rect245*rect;void*b;u32 count;} Res245;
extern Res245 sprite_resource_table[];extern s32 sprite_active_resource,sprite_draw_state;extern Rect245 sprite_stretch_descriptor;extern u32 D_089729C4;
void sprite_set_pos_color(s16,s16,u16,s32);void draw_textured_tile(void*,void*,s32,s32);
void sprite_draw_centered_scaled_uv(u16 id,s32 value,u16 x,u16 y,s32 color,float scale){
Res245*p=&sprite_resource_table[sprite_active_resource];
if(id<p->count){u16 w,h;sprite_stretch_descriptor.raw=p->rect[id].raw;w=sprite_stretch_descriptor.r.w;h=sprite_stretch_descriptor.r.h;sprite_stretch_descriptor.r.w=(s32)(w*scale);sprite_stretch_descriptor.r.h=(s32)(h*scale);{s32 dx=w-sprite_stretch_descriptor.r.w; s32 dy=h-sprite_stretch_descriptor.r.h;sprite_draw_state=value;sprite_set_pos_color((s16)(x+(u16)(dx>>1)),(s16)(y+(u16)(dy>>1)),65535,color);}draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);}}