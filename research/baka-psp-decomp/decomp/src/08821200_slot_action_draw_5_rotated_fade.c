static inline void set_position(f32 *p,f32 x,f32 y,f32 z,f32 w){p[0]=x;p[1]=y;p[2]=z;p[3]=w;}
extern u8 D_08958820[],D_089588E0[];
extern f32 D_089353EC[];
extern u32 slot_action_fade_color(s32,s32,s32,u32);
extern void slot_action_build_quad(s32,s32,s16,s16,u32);
extern void quad_draw_z_rotated_scaled(void*,void*,void*,s32,f32,f32);
void slot_action_draw_5_rotated_fade(void *unused,u8 *p,s16 x,s16 y,u32 color){f32 pos[4]={0.f,0.f,0.f,0.f};f32 fx,fy;u32 c;set_position(pos,fx=(f32)x,fy=(f32)y,0.f,0.f);c=slot_action_fade_color(p[1],7,32,color);slot_action_build_quad(5,0,(s16)fx,(s16)fy,c);quad_draw_z_rotated_scaled(D_08958820,D_089588E0,pos,0,D_089353EC[p[2]],1.f);}