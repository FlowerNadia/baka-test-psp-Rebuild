typedef union{f32 m[16];u32 w[16];}M;
typedef struct{f32 x,y,z;}V;
typedef struct{f32 x,y,z,w;}V4;
typedef struct{V pos,rot,scale;u32 handle,state;f32 alpha;s32 mode;}Obj;
extern void vfpu_matrix4_identity(M*);extern void vfpu_matrix4_rotate_zyx(M*,M*,V4*);extern void vfpu_matrix4_multiply(M*,M*,M*);
extern void gu_set_ambient_light(u32);extern void gu_set_color_material(s32);
extern void gmo_draw_with_matrix(u32,M*);extern void gmo_animate_and_draw_with_matrix(u32,M*,s32,f32);
void gmo_object_draw(Obj*p){
struct{M first,trans,rot,scale,final,b,a;V4 angles;M c,t;u8 pad1[64];M e,u;u8 pad2[64];}loc;
f32 x,y,z;
x=p->pos.x;y=p->pos.y;z=p->pos.z;vfpu_matrix4_identity(&loc.trans);loc.trans.m[12]=x;loc.trans.m[13]=y;loc.trans.m[14]=z;
x=p->rot.x;y=p->rot.y;z=p->rot.z;vfpu_matrix4_identity(&loc.rot);loc.angles.x=x;loc.angles.w=0.f;loc.angles.y=y;loc.angles.z=z;vfpu_matrix4_rotate_zyx(&loc.rot,0,&loc.angles);
x=p->scale.x;y=p->scale.y;z=p->scale.z;vfpu_matrix4_identity(&loc.scale);loc.scale.m[0]*=x;loc.scale.m[5]*=y;loc.scale.m[10]*=z;
vfpu_matrix4_multiply(&loc.t,&loc.trans,&loc.rot);
loc.c.m[0]=loc.t.m[0];loc.c.m[1]=loc.t.m[1];loc.c.m[2]=loc.t.m[2];loc.c.m[3]=loc.t.m[3];loc.c.m[4]=loc.t.m[4];loc.c.m[5]=loc.t.m[5];loc.c.m[6]=loc.t.m[6];loc.c.m[7]=loc.t.m[7];loc.c.m[8]=loc.t.m[8];loc.c.m[9]=loc.t.m[9];loc.c.m[10]=loc.t.m[10];loc.c.m[11]=loc.t.m[11];loc.c.m[12]=loc.t.m[12];loc.c.m[13]=loc.t.m[13];loc.c.m[14]=loc.t.m[14];loc.c.m[15]=loc.t.m[15];loc.a=loc.c;loc.first=loc.a;
vfpu_matrix4_multiply(&loc.u,&loc.first,&loc.scale);
loc.e.m[0]=loc.u.m[0];loc.e.m[1]=loc.u.m[1];loc.e.m[2]=loc.u.m[2];loc.e.m[3]=loc.u.m[3];loc.e.m[4]=loc.u.m[4];loc.e.m[5]=loc.u.m[5];loc.e.m[6]=loc.u.m[6];loc.e.m[7]=loc.u.m[7];loc.e.m[8]=loc.u.m[8];loc.e.m[9]=loc.u.m[9];loc.e.m[10]=loc.u.m[10];loc.e.m[11]=loc.u.m[11];loc.e.m[12]=loc.u.m[12];loc.e.m[13]=loc.u.m[13];loc.e.m[14]=loc.u.m[14];loc.e.m[15]=loc.u.m[15];loc.b=loc.e;loc.final=loc.b;
gu_set_ambient_light(p->state);gu_set_color_material(3);
if(p->mode)gmo_animate_and_draw_with_matrix(p->handle,&loc.final,p->mode,p->alpha);
else gmo_draw_with_matrix(p->handle,&loc.final);
}