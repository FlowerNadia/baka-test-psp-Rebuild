/* identical to adxf_read_sj32 (matched), with its names changed by decompdecomp */
typedef struct Obj Obj; typedef struct VT {void *x[3]; void (*close)(Obj*);} VT; struct Obj{VT *vt;};
typedef struct AD {s8 a,kind,b,c; void *handle; Obj *sj; s32 n,pos; s32 pad[3]; s32 a20; void *a24; s32 a28,a2c,a30;} AD;
extern void adxf_enter(void),adxf_leave(void),adx_report_error(const char*);
extern s32 adxf_start_sj_read(AD*,s32,void*);
extern void adxf_noop(s32,void*);
extern s32 D_08B23A9C;
extern char D_0894E288[],D_0894E2B0[],D_0894E2DC[],D_0894E304[];
s32 adxf_read_sj32_alias(AD*p,s32 n,void*sj){s32 r;adxf_enter();if(!p){r=-3;adx_report_error(D_0894E288);}else if(n<0){r=-3;adx_report_error(D_0894E2B0);}else if(!sj){r=-3;adx_report_error(D_0894E2DC);}else {r=0;if(p->kind!=2){r=adxf_start_sj_read(p,n,sj);p->b=1;}}adxf_leave();return r;}
void adxf_release_owned_sj(AD*p){Obj*q=p->sj;if(q&&!p->b){if(D_08B23A9C==1)adxf_noop(p->a20,p->a24);q=p->sj;p->sj=0;q->vt->close(q);}}
s32 adxf_tell(AD*p){s32 r=-3;adxf_enter();if(p)r=p->pos;else adx_report_error(D_0894E304);adxf_leave();return r;}
extern s32 adxf_resolve_member_info(s32,s32,s32,s32*,s32*,s32*,s32*);
extern s32 adxf_partition_path_ptr(s32);
extern void adxstmf_open_range_async(void*,s32,s32,s32,s64);
s32 adxf_bind_afs_member_async(AD*p,s32 a,s32 b){s32 v[4];s32 r;if(adxf_resolve_member_info(a,b,0,&v[0],&v[1],&v[2],&v[3])>=0){s32 y=v[1],x=v[0],t;p->pos=0;p->a2c=y;p->a30=x;t=adxf_partition_path_ptr(a);p->n=v[2];adxstmf_open_range_async(p->handle,t,x,y,(s64)v[3]);r=0;}else r=-3;return r;}