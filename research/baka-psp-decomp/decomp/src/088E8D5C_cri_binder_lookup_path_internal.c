typedef struct {s32 a,b,c,d,e,f;} Result90;
typedef struct {s32 a,b,c,d; Result90 out; s32 tail[14];} Request90;
extern s32 cri_binder_execute_lookup(void*,Request90*,s32,s32),cri_binder_parse_member_id(s32,u16*);
extern void cri_binder_apply_alternate_source(Result90*,s32);
extern s32 cri_binder_lookup_id_internal(void*,s32,s32,Result90*,s32,s32);
s32 cri_binder_lookup_path_internal(void *a,s32 b,s32 c,s32 n,Result90 *out,s32 e){
Request90 req;u16 mode;s32 r;
if((a!=0)&(c!=1)){
 if(cri_binder_parse_member_id(b,&mode)!=0)return cri_binder_lookup_id_internal(a,mode,n,out,e,0);
}
req.tail[0]=0;req.tail[11]=0;
req.a=n;req.b=b;req.c=-1;req.d=c;req.out.a=0;req.out.f=0;
r=cri_binder_execute_lookup(a,&req,0,e);
if((r==0)&(n!=0)){if(out)*out=req.out;else cri_binder_apply_alternate_source(&req.out,n);}
else if(out){out->a=0;out->b=0;out->c=0;out->d=0;out->e=0;out->f=0;}
return r;
}