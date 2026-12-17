typedef union {struct{u16 x,y,w,h;};u32 words[2];u64 whole;} Rect;
typedef struct {void *p; Rect *rect; s32 *ids;u32 count;} Res;
extern Res sprite_resource_table[];extern s32 sprite_draw_state,sprite_active_resource;extern Rect sprite_stretch_descriptor;
extern void sprite_set_pos_color(s16,s16,u16,s32);extern void draw_textured_tile(void*,void*,s32,s32);
void sprite_draw_scaled_size_about_point(u16 id,Rect *rp,s32 arg1,s16 x,s16 y,s16 cx,s16 cy,s32 mode,f32 scale){
struct{u64 pad;Rect box;} l;
l.box=*rp;
if(id<sprite_resource_table[sprite_active_resource].count){u16 dx,dy;u16 px,py;s32 texture;
sprite_stretch_descriptor.whole=sprite_resource_table[sprite_active_resource].rect[id].whole;
dx=(u16)(s32)((cx-(x+(l.box.w>>1)))*scale);dy=(u16)(s32)((cy-(y+(l.box.h>>1)))*scale);
texture=arg1;sprite_stretch_descriptor.w=(u16)(s32)(l.box.w*scale);sprite_stretch_descriptor.h=(u16)(s32)(l.box.h*scale);
if(texture==-1)texture=sprite_resource_table[sprite_active_resource].ids[id];px=dx+(sprite_stretch_descriptor.w>>1);py=dy+(sprite_stretch_descriptor.h>>1);
sprite_draw_state=texture;sprite_set_pos_color((s16)(cx-px),(s16)(cy-py),65535,mode);draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);}}