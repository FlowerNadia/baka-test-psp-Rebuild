extern void slot_action_build_quad(s32,s32,s16,s16);
extern void quad_draw_z_rotated_scaled(void*,void*,f32*,s32,f32,f32);
extern f32 D_08935300[],D_089352E4[];extern u8 D_08958820[],D_089588A0[];
typedef struct {u16 pad[4];u16 width;} A;typedef struct {u8 pad[2];u8 kind;} B;
static inline void zero4(f32*v){v[0]=0.f;v[1]=0.f;v[2]=0.f;v[3]=0.f;}
void slot_action_draw_0_rotated(A*a,B*b,s16 x,s16 y){f32 v[4];zero4(v);v[0]=(f32)(x+a->width);v[1]=(f32)y;v[2]=0.f;v[3]=0.f;slot_action_build_quad(0,0,(s16)v[0],(s16)v[1]);quad_draw_z_rotated_scaled(D_08958820,D_089588A0,v,0,D_08935300[b->kind],D_089352E4[b->kind]);}