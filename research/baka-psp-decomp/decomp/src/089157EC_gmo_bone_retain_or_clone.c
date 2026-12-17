/* Hypothesis: original immediate parent assignment plus union alias representation schedules it before flag store without changing capture order. */
typedef struct V4 {s32 x,y,z,w;} V4;
typedef struct Mat { V4 v[4]; } Mat;
typedef struct Obj { s32 pad[4]; union {struct Obj *ptr;s32 bits;} parent; s32 refs, flags; void *a,*b,*c,*d; s32 na,nb,nc,nd,e,f; union {f32 f;s32 bits;} g; s32 h,i,j,k,l,m,n,o,p,q; V4 v[4]; Mat m1,m2; s32 tail[4]; } Obj;
extern Obj *gmo_bone_create(s32);extern void gmo_copy_owner_link(Obj*,Obj*);extern s32 gmo_copy_pool0_array(void*,void*,s32);extern void gmo_bone_release(Obj*);
Obj *gmo_bone_retain_or_clone(Obj *s,s32 flags) {Obj *d;if(!s)return 0;if(!(flags&17)){s->refs++;return s;}
d=gmo_bone_create(0); if(!d)return 0;gmo_copy_owner_link(d,s);
if(!gmo_copy_pool0_array(&d->a,s->a,s->na*4) || !gmo_copy_pool0_array(&d->b,s->b,s->nb*4) || !gmo_copy_pool0_array(&d->c,s->c,s->nc*4) || !gmo_copy_pool0_array(&d->d,s->d,s->nd*64)) {gmo_bone_release(d);return 0;}
d->parent.ptr=gmo_bone_retain_or_clone(s->parent.ptr,0);
s32 t_flags=s->flags;s32 t_na=s->na;s32 t_nb=s->nb;s32 t_nc=s->nc;s32 t_nd=s->nd;s32 t_e=s->e;s32 t_f=s->f;f32 t_g=s->g.f;s32 t_h=s->h;s32 t_i=s->i;s32 t_j=s->j;
d->flags=t_flags;d->na=t_na;d->nb=t_nb;d->nc=t_nc;d->nd=t_nd;d->e=t_e;d->f=t_f;d->g.f=t_g;d->h=t_h;d->i=t_i;d->j=t_j;
s32 *sr=(s32*)s,*dr=(s32*)d;
dr[21]=sr[21];dr[22]=sr[22];dr[23]=sr[23];dr[24]=sr[24];dr[25]=sr[25];dr[28]=sr[28];
{s32 a=sr[32],b=sr[36],c=sr[40];dr[32]=a;dr[36]=b;dr[40]=c;}{s32 a=sr[29],b=sr[33],c=sr[37];s32 e=sr[41];dr[29]=a;dr[33]=b;dr[37]=c;dr[41]=e;}{s32 a=sr[30],b=sr[34],c=sr[38];s32 e=sr[42];dr[30]=a;dr[34]=b;dr[38]=c;dr[42]=e;}{s32 a=sr[31],b=sr[35],c=sr[39];s32 e=sr[43];dr[31]=a;dr[35]=b;dr[39]=c;dr[43]=e;}
d->m1=s->m1;d->m2=s->m2;dr[76]=sr[76];dr[77]=sr[77];dr[78]=sr[78];dr[79]=sr[79];return d;}