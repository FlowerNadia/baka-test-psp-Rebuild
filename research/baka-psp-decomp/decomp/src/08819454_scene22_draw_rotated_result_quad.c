typedef struct {f32 x,y,z,w;} Vec4;
typedef struct {u32 a,color,c,d;} Vertex;
extern Vertex D_08957F10[4],D_08957F90[4];
extern Vec4 D_08957ED0[4],D_08957F50[4];
typedef struct {u8 pad[6];u8 mode;u8 pad2[4];u8 variant;} Config;
extern Config D_0896ABFC;
extern void quad_draw_z_rotated_scaled(Vertex*,Vec4*,Vec4*,s32,f32,f32);
void scene22_draw_rotated_result_quad(s32 color){Vec4 pos={0.f,0.f,0.f,0.f};Vertex *v,*p;Vec4 *t;s32 i;
if(D_0896ABFC.mode){pos.x=115.f;pos.y=176.f;}else{pos.x=115.f;pos.y=201.f;}
if(D_0896ABFC.variant){v=D_08957F10;t=D_08957ED0;}else{v=D_08957F90;t=D_08957F50;}
i=0;p=v;do{p->color=color;i++;p++;}while(i<4);
quad_draw_z_rotated_scaled(v,t,&pos,0,-0.31415927f,1.f);}