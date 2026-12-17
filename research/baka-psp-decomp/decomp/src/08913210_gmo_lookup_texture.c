typedef struct {char pad[0x14];s32 flags; s32 *a,*b,*c,*d,*e;s32 na,nb,nc,nd,ne;} Obj3;
extern s32 gmo_grow_pointer_table(s32 **,s32,s32);
extern s32 gmo_replace_bone(Obj3 *,s32,s32,s32);
s32 gmo_get_material(Obj3 *p,s32 i) {s32 r; i&=0xfff;r=0;if(p){s32 v=0;if(i<p->nc)v=p->c[i];r=v;}return r;}
s32 gmo_get_motion(Obj3 *p,s32 i) {s32 r; i&=0xfff;r=0;if(p){s32 v=0;if(i<p->ne)v=p->e[i];r=v;}return r;}
s32 gmo_resize_bone_table(Obj3 *p,s32 n) {
s32 old,i;
if((p==0) | (n<0))return 0;
old=p->na;
for(i=n;i<old;i++) gmo_replace_bone(p,i,0,0);
if(!gmo_grow_pointer_table(&p->a,old,n))return 0;
p->na=n;return 1;
}
void *gmo_get_uv_transform(Obj3 *p) {
void *v=(char *)p+0x110; void *r=0;if(p){if(!(p->flags&4))v=0;r=v;}return r;
}
extern s32 (*D_08AEA588)();
extern char D_08949B6C[];
extern void gmo_pool_free(s32,s32);
s32 gmo_lookup_texture(void *p) {s32 r=0; s32 (*cb)()=D_08AEA588;if(cb){if(!p)goto default_arg; invoke:r=cb(p);}return r;default_arg:p=D_08949B6C;goto invoke;}
void gmo_free_pool2(s32 a){if(a)gmo_pool_free(2,a);}
void gmo_free_pool1(s32 a){if(a)gmo_pool_free(1,a);}
