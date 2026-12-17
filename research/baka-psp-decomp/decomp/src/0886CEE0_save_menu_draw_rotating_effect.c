typedef struct {f32 x,y,z,w;} Vec;
static inline void initvec(void*p){((f32*)p)[0]=0.f;((f32*)p)[1]=0.f;((f32*)p)[2]=0.f;((f32*)p)[3]=0.f;}
extern u8 D_0895B550[],D_0895B590[];typedef struct {u8 pad[0x84C];f32 angle;} State;extern State savedata_work;
void angle_add_wrap_pi_forward(f32*,f32);void quad_draw_z_rotated_scaled(void*,void*,Vec*,s32,f32,f32);
void save_menu_draw_rotating_effect(void){Vec pos;s16 phase;f32 scale;u8 alpha;s32 i;u8*p;f32 angle;
initvec(&pos);pos.x=418.f;pos.y=76.f;pos.z=0.f;pos.w=0.f;
angle_add_wrap_pi_forward(&savedata_work.angle,0.04f);
angle=savedata_work.angle;phase=(s16)((s16)(s32)((angle*180.f)/3.1415927f+360.f)%90);
if(phase<15){scale=1.f;alpha=255;}else if(phase<30){scale=1.075f;alpha=255;}else if(phase<45){scale=1.125f;alpha=228;}else if(phase<60){scale=1.15f;alpha=178;}else if(phase<75){scale=1.175f;alpha=152;}else {scale=1.2f;alpha=102;}
i=0;p=D_0895B550;do{p[7]=alpha;i++;p+=16;}while(i<4);
quad_draw_z_rotated_scaled(D_0895B550,D_0895B590,&pos,0,angle,scale);
}