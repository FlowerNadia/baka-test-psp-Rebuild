typedef struct {f32 x,y,z,w;} V4;typedef struct {f32 m0,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,m13,m14,m15;} M4;extern const f32 D_08956E88;
M4 *gmo_mat4_from_quaternion(M4*a,const V4*q){f32 y=q->y,x=q->x,z=q->z;f32 y2=y+y,x2=x+x,z2=z+z;f32 yy=y2*y,w2=q->w+q->w,xx=x2*x;f32 one=D_08956E88,wx=w2*x,wy=w2*y,yz=y2*z,zx=z2*x,xx1=one-xx,zz=z2*z,xy=x2*y,wz=w2*z;f32 r0=(one-yy)-zz,r1=xy+wz,r2=zx-wy,r4=xy-wz,r5=xx1-zz,r6=yz+wx,r8=zx+wy,r9=yz-wx,r10=xx1-yy;a->m0=r0;a->m1=r1;a->m2=r2;a->m4=r4;a->m5=r5;a->m6=r6;a->m8=r8;a->m9=r9;a->m10=r10;a->m15=one;a->m3=0;a->m7=0;a->m11=0;a->m12=0;a->m13=0;a->m14=0;return a;}
extern s32 gim_texture_release(s32);
extern s32 gim_texture_retain_or_clone(s32,s32);
void gmo_texture_set_handle(void*p,s32 a,s32 b){s32 t;if(p){t=*(s32*)((u8*)p+16);if(a!=t){gim_texture_release(t);*(s32*)((u8*)p+16)=gim_texture_retain_or_clone(a,b);}}}
extern void gmo_object_set_owner(void*);
void gmo_texture_set_owner(void*p){if(p)gmo_object_set_owner(p);}
extern void*gmo_call_aux_query(s32);extern void gmo_set_render_state_object(void*);extern s32 gim_texture_get_uv_transform(void*);extern void gmo_set_uv_transform_layer(s32,s32);
void gmo_texture_bind_for_pass(void*p,s32 a){void*t;if(p)t=*(void**)((u8*)p+16);else t=gmo_call_aux_query(a);gmo_set_render_state_object(t);gmo_set_uv_transform_layer(0,gim_texture_get_uv_transform(t));}