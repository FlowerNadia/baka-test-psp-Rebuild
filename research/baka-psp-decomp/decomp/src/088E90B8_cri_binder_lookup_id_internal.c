typedef struct {s32 a,b,c,d,e,f;} Result90;
typedef struct {s32 a,b,c,d; Result90 out; s32 tail[14];} Request90;
extern s32 cri_binder_execute_lookup(void*,Request90*,s32,s32);
extern void cri_binder_apply_alternate_source(Result90*,s32);
s32 cri_binder_lookup_id_internal(void *a,s32 mode,s32 n,Result90 *out,s32 e,s32 f) {
 Request90 req;
 s32 r;
 req.tail[0]=0;req.tail[11]=0;
 req.a=n; req.b=0;req.c=mode&0xffff;req.d=0;
 req.out.a=0;req.out.f=0;
 r=cri_binder_execute_lookup(a,&req,f,e);
 if((r==0)&(n!=0)){
  if(out)*out=req.out;
  else cri_binder_apply_alternate_source(&req.out,n);
 }else if(out) {out->a=0;out->b=0;out->c=0;out->d=0;out->e=0;out->f=0;}
 return r;
}