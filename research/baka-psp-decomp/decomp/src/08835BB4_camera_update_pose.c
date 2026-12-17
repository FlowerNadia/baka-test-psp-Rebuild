typedef union { struct { float x,y,z; }; int w[3]; } V;
typedef union { float m[16]; int w[16]; } M;
typedef struct { V pos,look; char pad[216]; V src,rot,target; char pad2[12]; void *vt; } Obj;
void vfpu_matrix4_identity(M*);
void vfpu_matrix4_rotate_x(M*,int,float); void vfpu_matrix4_rotate_y(M*,int,float); void vfpu_matrix4_rotate_z(M*,int,float);
void vfpu_matrix4_multiply(M*,M*,M*); void mat4_transform_point3(V*,V*,M*);
static inline float radians(float x) { return (x<180.f?x/180.f:(x-360.f)/180.f)*3.1415927f; }
void camera_update_pose(Obj *p,int mode,int update) {
 struct { M first,final,x,y,z,b,a; V d,dtcopy,sumcopy,dt; char p0[12]; V sum; char p1[24]; M c,t; char p2[64]; M e,u; char p3[64]; } loc;
 float angle;
 if(mode==2) { p->pos=p->src; p->look=p->target; }
 else {
 angle=radians(p->rot.x); vfpu_matrix4_identity(&loc.x); vfpu_matrix4_rotate_x(&loc.x,0,angle);
 angle=radians(p->rot.y); vfpu_matrix4_identity(&loc.y); vfpu_matrix4_rotate_y(&loc.y,0,angle);
 angle=radians(p->rot.z); vfpu_matrix4_identity(&loc.z); vfpu_matrix4_rotate_z(&loc.z,0,angle);
 vfpu_matrix4_multiply(&loc.t,&loc.x,&loc.y);
 loc.c.m[0]=loc.t.m[0];loc.c.m[1]=loc.t.m[1];loc.c.m[2]=loc.t.m[2];loc.c.m[3]=loc.t.m[3];loc.c.m[4]=loc.t.m[4];loc.c.m[5]=loc.t.m[5];loc.c.m[6]=loc.t.m[6];loc.c.m[7]=loc.t.m[7];loc.c.m[8]=loc.t.m[8];loc.c.m[9]=loc.t.m[9];loc.c.m[10]=loc.t.m[10];loc.c.m[11]=loc.t.m[11];loc.c.m[12]=loc.t.m[12];loc.c.m[13]=loc.t.m[13];loc.c.m[14]=loc.t.m[14];loc.c.m[15]=loc.t.m[15]; loc.a=loc.c; loc.first=loc.a;
 vfpu_matrix4_multiply(&loc.u,&loc.first,&loc.z);
 loc.e.m[0]=loc.u.m[0];loc.e.m[1]=loc.u.m[1];loc.e.m[2]=loc.u.m[2];loc.e.m[3]=loc.u.m[3];loc.e.m[4]=loc.u.m[4];loc.e.m[5]=loc.u.m[5];loc.e.m[6]=loc.u.m[6];loc.e.m[7]=loc.u.m[7];loc.e.m[8]=loc.u.m[8];loc.e.m[9]=loc.u.m[9];loc.e.m[10]=loc.u.m[10];loc.e.m[11]=loc.u.m[11];loc.e.m[12]=loc.u.m[12];loc.e.m[13]=loc.u.m[13];loc.e.m[14]=loc.u.m[14];loc.e.m[15]=loc.u.m[15]; loc.b=loc.e; loc.final=loc.b;
 if(mode==0) {mat4_transform_point3(&p->pos,&p->src,&loc.final); mat4_transform_point3(&p->look,&p->target,&loc.final);}
 else if(mode==1) {
 { float x=p->src.x-p->target.x,y=p->src.y-p->target.y,z=p->src.z-p->target.z; loc.dt.x=x;loc.dt.y=y;loc.dt.z=z; }
 loc.dtcopy=loc.dt; loc.d=loc.dtcopy;mat4_transform_point3(&loc.d,&loc.d,&loc.final);
 {float x=p->target.x+loc.d.x,y=p->target.y+loc.d.y,z=p->target.z+loc.d.z;loc.sum.x=x;loc.sum.y=y;loc.sum.z=z;}
 {int x=loc.sum.w[0],y=loc.sum.w[1],z=loc.sum.w[2];p->pos.w[0]=x;p->pos.w[1]=y;loc.sumcopy.w[0]=x;p->pos.w[2]=z;loc.sumcopy.w[1]=y;loc.sumcopy.w[2]=z;}p->look=p->target;
 }
 }
 if(update) { struct Entry {short offset,pad; void(*fn)(void*);}; struct Entry *v=(struct Entry*)p->vt+1; v->fn((char*)p+v->offset);}
}