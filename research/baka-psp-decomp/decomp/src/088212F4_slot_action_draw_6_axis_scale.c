static inline void set_position(f32*p,f32 x,f32 y,f32 z,f32 w){p[0]=x;p[1]=y;p[2]=z;p[3]=w;}
extern u8 D_08958820[],D_08958920[];
extern f32 D_08935448[],D_0893545C[];
extern u32 slot_action_fade_color(s32,s32,s32,u32);
extern void slot_action_build_quad(s32,s32,s16,s16,u32);
extern void quad_draw_z_rotated_axis_scale(void*,void*,void*,s32,void*,f32);
void slot_action_draw_6_axis_scale(void*unused,u8*p,s16 x,s16 y,u32 color){
f32 pos[4]={0.f,0.f,0.f,0.f};f32 scale[4]={1.f,1.f,1.f,1.f};f32 fx,fy;u32 c;
set_position(pos,fx=(f32)x,fy=(f32)y,0.f,0.f);
c=slot_action_fade_color(p[1],5,32,color);slot_action_build_quad(6,0,(s16)fx,(s16)fy,c);
scale[0]=D_08935448[p[2]];scale[1]=D_0893545C[p[2]];
quad_draw_z_rotated_axis_scale(D_08958820,D_08958920,pos,0,scale,0.f);}