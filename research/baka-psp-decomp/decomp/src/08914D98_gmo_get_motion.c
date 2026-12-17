typedef struct {char pad[0x14];s32 flags; s32 *a,*b,*c,*d,*e;s32 na,nb,nc,nd,ne;} Obj3;
extern s32 gmo_grow_pointer_table(s32 **,s32,s32);
extern void gmo_replace_bone(Obj3 *,s32,s32,s32);
s32 gmo_get_material(Obj3 *p,s32 i) {s32 r; i&=0xfff;r=0;if(p){s32 v=0;if(i<p->nc)v=p->c[i];r=v;}return r;}
s32 gmo_get_motion(Obj3 *p,s32 i) {s32 r; i&=0xfff;r=0;if(p){s32 v=0;if(i<p->ne)v=p->e[i];r=v;}return r;}
s32 gmo_resize_bone_table(Obj3 *p,s32 n) {
s32 r=0,old,i;
if(!((p==0)|(n<0))) {
old=p->na;
for(i=n;i<old;i++) gmo_replace_bone(p,i,0,0);
r=0;
if(gmo_grow_pointer_table(&p->a,old,n)){p->na=n;r=1;}
}
return r;
}
void *gmo_get_uv_transform(Obj3 *p) {
void *r=0;if(p){void *v=(char *)p+0x110;r=(p->flags&4)?v:0;}return r;
}