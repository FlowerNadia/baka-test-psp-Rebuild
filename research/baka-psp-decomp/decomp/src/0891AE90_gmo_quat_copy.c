typedef struct{u8 pad[0x20];s32 *a; s32 pad24,n;} ObjAB;
s32 gmo_motion_get_curve_chunk(ObjAB*p,s32 i){s32 r;i&=0xfff;r=0;if(p){s32 v=0;if(i<p->n)v=p->a[i];r=v;}return r;}
extern void gmo_object_set_owner(void*);
void gmo_motion_set_owner(void*p){if(p)gmo_object_set_owner(p);}
void gmo_quat_set(f32*,f32,f32,f32,f32);void gmo_uv_transform_set(f32*,f32,f32,f32,f32);
void gmo_quat_copy(f32*a,const f32*b){gmo_quat_set(a,b[0],b[1],b[2],b[3]);}
void gmo_uv_transform_copy(f32*a,const f32*b){gmo_uv_transform_set(a,b[0],b[1],b[2],b[3]);}