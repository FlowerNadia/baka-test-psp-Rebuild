typedef u32 __attribute__((aligned(1))) UWordF;
typedef u64 __attribute__((aligned(1))) UDoubleF;
typedef struct RectF {u16 w,h; s16 sw,sh;} RectF;
typedef struct DrawF {RectF rect; s32 a,b; u16 x,y,z;} DrawF;
typedef struct EntryF {u8 p[22];volatile u16 flags;s32 option;u32 pad;RectF rect;} EntryF;
typedef struct StateF {u16 index;u8 p[4];u8 scale;u8 p2[13];f32 sx,sy;} StateF;
typedef struct TexF {u8 p[8];u16 w,h;} TexF;
extern UWordF D_0895A410;
extern EntryF group7_anim_configs[];extern s32 group7_anim_handle;extern DrawF group7_anim_tile_params;extern StateF group7_anim_state;
extern u8 group7_anim_is_ready(void);extern void group7_anim_submit_render_commands(void);
extern TexF *gim_texture_get_image(s32);extern void gim_texture_set_blend_preset(s32,s32);
extern void draw_textured_tile(void*,void*,u8,u8);
extern void gu_emit_scaled_s8_command_c8(s32,f32);
extern void gu_set_blend_func(s32,s32,s32,s32,s32);
static inline void setDrawF(s32 a,u16 x,s32 b,u16 y){group7_anim_tile_params.a=a;group7_anim_tile_params.b=b;group7_anim_tile_params.x=x;group7_anim_tile_params.y=y;}
static inline void renderF(void*a,void*b,u8 c,u8 d){draw_textured_tile(a,b,c,d);}
void group7_anim_draw(s32 arg0,s16 arg1,s16 arg2,s32 arg3,s32 arg4){
 TexF *tex;EntryF *e;
 if(group7_anim_is_ready()){s32 handle=group7_anim_handle;if(handle){
 tex=gim_texture_get_image(handle);
 if(tex){
 {s32 option=group7_anim_configs[group7_anim_state.index].option;if(option)gim_texture_set_blend_preset(group7_anim_handle,option);}
 group7_anim_submit_render_commands();
 setDrawF(arg0,arg1,arg4,arg2);group7_anim_tile_params.z=arg3;
 if(group7_anim_state.scale){
 group7_anim_tile_params.rect.w=tex->w;group7_anim_tile_params.rect.h=tex->h;
 group7_anim_tile_params.rect.sw=(s32)((f32)group7_anim_tile_params.rect.w*group7_anim_state.sx);
 group7_anim_tile_params.rect.sh=(s32)((f32)group7_anim_tile_params.rect.h*group7_anim_state.sy);
 }else{
 e=&group7_anim_configs[group7_anim_state.index];{u64 rect=*(u64 *)((u8*)e+32);u16 flags=e->flags;*(UDoubleF *)&group7_anim_tile_params=rect;
 renderF(&group7_anim_tile_params.a,&group7_anim_tile_params,(u8)flags,0);}
 }
 gu_emit_scaled_s8_command_c8(0,0.0f);
 if(group7_anim_configs[group7_anim_state.index].option){
 gim_texture_set_blend_preset(group7_anim_handle,0);gu_set_blend_func(0,2,3,0,0);
 }
 }
 }
 }
}
