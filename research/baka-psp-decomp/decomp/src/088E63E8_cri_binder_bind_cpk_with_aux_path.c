typedef struct B {s32 type,p4,p8,pC,p10,p14,p18,p1C,p20,p24,p28,p2C,p30,p34;char rest[8];} B;
typedef struct C {char p[0x1dc];u32 flags;void * volatile buf;} C;
typedef struct A {char p[0x1c];s32 state;char q[0x18];s32 owned;void *ctx;} A;
extern void memset(void *,s32,s32);
extern void cri_binder_calc_cpk_aux_work_size(s32,s32,s32,s32,s32 *);
extern A *cri_binder_bind_cpk_internal(s32,s32,s32,u32,s32,s32*,s32);
extern u32 cri_binder_prepare_aux_source(s32,s32,B*,void*);
extern void cri_binder_start_aux_open(B*);
extern B *cri_binder_alloc_work(s32);
extern void cri_binder_free_work(s32,s32);
extern A *cri_binder_lookup_bind_id(s32);
extern void cpk_mount_init_checksum_loader(void*,s32,s32,s64);
static inline void clear_flags(C*p){u32 x=p->flags;x=__builtin_allegrex_ins(x,0,0,1);p->flags=x;}
s32 cri_binder_bind_cpk_with_aux_path(s32 a,s32 b,s32 c,s32 d,s32 e,B *buf,s32 size,s32 *id){
 s32 n=size;s32 owned=0;B *p=buf;u32 end;A *obj;s32 ret;
 if(!buf){cri_binder_calc_cpk_aux_work_size(b,c,d,e,&n);p=cri_binder_alloc_work(n);if(!p){ret=-1;goto out;}owned=(s32)p;}
 memset(p,0,n);
 end=cri_binder_prepare_aux_source(b,c,p,(char*)p+0x38);p->p34=0;
 end=end+31;end=__builtin_allegrex_ins(end,0,0,5);
 obj=cri_binder_bind_cpk_internal(a,d,e,end,n-(end-(u32)p),id,0);
 if(__builtin_expect(obj!=0,1)){ goto check; release: ret=(s32)obj; cri_binder_free_work(owned,ret); done: ret=(s32)obj; goto out; check: if(owned) goto release; goto done; }
 obj=cri_binder_lookup_bind_id(*id);
 if(owned)obj->owned=owned;
 { C *ctx;
 if(p->type==1){cri_binder_start_aux_open(p);ctx=obj->ctx;}
 else {ctx=obj->ctx;if(p->type==2){cpk_mount_init_checksum_loader((char*)ctx+32,p->p20,p->p8,*(s64*)&p->p10);ctx=obj->ctx;}}
 *(volatile s32 *)&obj->state=3;
 ctx->buf=p;clear_flags((C*)obj->ctx);
 ret=0;}
out:
 return ret;
}
