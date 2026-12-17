typedef struct{u32 a;f32 b;u32 c,d,e,f,g,h;f32 i;} State3;
typedef struct{u32 w[16];} Matrix3;
typedef struct {u32 pad[4];s32 refs;u32 value;void **a,**b,**c,**d,**e;s32 na,nb,nc,nd,ne;State3 state;s32*meta;u32 gap[2];Matrix3 m;volatile u32 b0,b4,b8,bc,c0,c4,c8,cc;Matrix3 n;volatile u32 x110,x114,x118,x11c;} Obj3;
extern Obj3*gmo_resource_create(s32);extern void gmo_resource_release(Obj3*),gmo_copy_owner_link(Obj3*,Obj3*);
extern s32 gmo_requires_conditional_clone(void),gmo_replace_array(void*,s32);extern void gmo_copy_pool0_array(void*,void*,s32);
extern void *gmo_bone_retain_or_clone(void*,s32),*gmo_part_retain(void*,s32),*gmo_material_retain_or_clone(void*,s32),*gmo_texture_retain_or_clone(void*,s32),*gmo_motion_retain_or_clone(void*,s32);
Obj3*gmo_resource_retain_or_clone(Obj3*p,s32 flags){
Obj3*q,*result=0;s32 fail,i;
if(!p)return 0;
if(flags&2){flags=(flags & ~2u);if(gmo_requires_conditional_clone())flags|=1;}
if(!flags){p->refs++;return p;}
q=gmo_resource_create(0);if(!q)return 0;
gmo_copy_owner_link(q,p);
if(!gmo_replace_array(&q->a,p->na*4)||!gmo_replace_array(&q->b,*(volatile s32 *)&p->nb*4)||!gmo_replace_array(&q->c,p->nc*4)||!gmo_replace_array(&q->d,*(volatile s32 *)&p->nd*4)||!gmo_replace_array(&q->e,*(volatile s32 *)&p->ne*4))goto failed;
flags=(flags & ~1u);flags|=2;fail=0;
for(i=0;i<p->na;i++){void *old=p->a[i];void *val=gmo_bone_retain_or_clone(old,flags);if((val==0)&(old!=0))fail=1;q->a[q->na++]=val;}
for(i=0;i<p->nb;i++){void *old=p->b[i];void *val=gmo_part_retain(old,flags);if((val==0)&(old!=0))fail=1;q->b[q->nb++]=val;}
for(i=0;i<p->nc;i++){void *old=p->c[i];void *val=gmo_material_retain_or_clone(old,flags);if((val==0)&(old!=0))fail=1;q->c[q->nc++]=val;}
for(i=0;i<p->nd;i++){void *old=p->d[i];void *val=gmo_texture_retain_or_clone(old,flags);if((val==0)&(old!=0))fail=1;q->d[q->nd++]=val;}
for(i=0;i<p->ne;i++){void *old=p->e[i];void *val=gmo_motion_retain_or_clone(old,flags);if((val==0)&(old!=0))fail=1;q->e[q->ne++]=val;}
if(fail)goto failed;
if(__builtin_expect(p->meta!=0,1))gmo_copy_pool0_array(&q->meta,p->meta,p->meta[0]*12+4);
{u32 v0=p->value;u32 v1=p->state.a;f32 v2=p->state.b;u32 v3=p->state.c;u32 v4=p->state.d;u32 v5=p->state.e;u32 v6=p->state.f;u32 v7=p->state.g;u32 v8=p->state.h;f32 v9=p->state.i;q->value=v0;q->state.a=v1;q->state.b=v2;q->state.c=v3;q->state.d=v4;q->state.e=v5;q->state.f=v6;q->state.g=v7;q->state.h=v8;q->state.i=v9;}q->m=p->m;q->b0=p->b0;q->b4=p->b4;q->b8=p->b8;q->bc=p->bc;q->c0=p->c0;q->c4=p->c4;q->c8=p->c8;q->cc=p->cc;q->n=p->n;q->x110=p->x110;q->x114=p->x114;q->x118=p->x118;*(u32 *)&q->x11c=p->x11c;return q;failed:gmo_resource_release(q);return 0;}
