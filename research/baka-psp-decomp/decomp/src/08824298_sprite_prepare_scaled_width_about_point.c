#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
typedef union {struct {u16 x,y,w,h;} r;u64 raw;} Rect;
typedef struct {void*a;Rect*rect;s32*values;u32 count;} Res;
extern Res sprite_resource_table[];extern s32 sprite_active_resource,sprite_draw_state;extern u64 sprite_stretch_descriptor;extern u32 D_089729C4;
void sprite_set_pos_color(s16,s16,u16,s32);
u16 sprite_prepare_scaled_width_about_point(u16 id,s32 value,u16 width,s16 x,s16 y,s16 cx,s16 cy,s32 color,f32 scale){
Res*p=&sprite_resource_table[sprite_active_resource];
if(id<p->count){s16 dx,dy,tx,ty; u32 v; s32 fw; f32 h; Rect*r=&p->rect[id]; sprite_stretch_descriptor=r->raw;F(&sprite_stretch_descriptor,u16,4)=width;
dx=(s32)((cx-(x+(F(&sprite_stretch_descriptor,u16,4)>>1)))*scale);
dy=(s32)((cy-(y+(F(&sprite_stretch_descriptor,u16,6)>>1)))*scale);
v=value;
fw=(s32)(F(&sprite_stretch_descriptor,u16,4)*scale);h=(f32)F(&sprite_stretch_descriptor,u16,6);F(&sprite_stretch_descriptor,u16,4)=fw;F(&sprite_stretch_descriptor,u16,6)=(s32)(h*scale);
if(value==-1)v=p->values[id];
sprite_draw_state=v;
tx=dx+(F(&sprite_stretch_descriptor,u16,4)>>1);ty=dy+(F(&sprite_stretch_descriptor,u16,6)>>1);
sprite_set_pos_color((s16)(cx-tx),(s16)(cy-ty),65535,color);return F(&sprite_stretch_descriptor,u16,4);}return 0;}