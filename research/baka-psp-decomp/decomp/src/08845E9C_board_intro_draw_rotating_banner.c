typedef union { struct {f32 x,y,z,w;}; f32 v[4]; } Vec;
typedef struct { u32 uv,color; s16 x,y,z,pad; } Vertex;
extern Vec D_0893CAA0[4];
extern u8 D_00FFFFFF[],D_015A0006[],D_01920006[],D_015A0150[],D_01920150[];
extern void *memset(void*,s32,u32);
extern void quad_draw_vector_rotated_scaled(Vertex*,Vec*,Vec*,void*,Vec*,f32);
void board_intro_draw_rotating_banner(s16 x,s16 y,s16 alpha,f32 angle) {
Vec pos; Vec rot; Vertex v[4];
pos.v[0]=0.0f;pos.v[1]=0.0f;pos.v[2]=0.0f;pos.v[3]=0.0f;
pos.x=x;pos.y=y;
rot.x=0.0f;rot.y=0.0f;rot.w=0.0f;rot.z=angle;
memset(v,0,64);
{u32 color=(alpha<<24)|(u32)D_00FFFFFF;v[3].color=color;v[2].color=color;v[1].color=color;v[0].color=color;}
v[0].uv=(u32)D_015A0006;v[1].uv=(u32)D_01920006;v[2].uv=(u32)D_015A0150;v[3].uv=(u32)D_01920150;
quad_draw_vector_rotated_scaled(v,D_0893CAA0,&pos,0,&rot,1.0f);
}