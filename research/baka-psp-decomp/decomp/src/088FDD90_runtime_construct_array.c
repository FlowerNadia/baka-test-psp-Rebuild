typedef struct VecCtx {s32 ptr,count,size,done,pad,allocated,cleanup,extra,extra2;} VecCtx;
extern s32 runtime_heap_alloc_lazy(s32);
extern void runtime_push_array_cleanup(void*,VecCtx*,s32);
extern void **runtime_exception_frame_head;
static inline s32 record_array_size(s32 ptr,s32 total,s32 n,s32 prefix){
 if(prefix){s32 *p=(s32*)(ptr-prefix);p[0]=total;p[1]=~n;}
 return 0;
}
static inline s32 alloc_array(s32 total,s32 (*alloc)(s32),s32 prefix){
 s32 amount=prefix+total;
 char *ptr;
 if(alloc==0)ptr=(char*)runtime_heap_alloc_lazy(amount);
 else ptr=(char*)alloc(amount);
 if(ptr)ptr+=prefix;
 return (s32)ptr;
}
s32 runtime_construct_array(s32 result,s32 n,s32 size,char *source,void (*ctor)(),s32 cleanup,s32 (*alloc)(s32),s32 extra,s32 extra2,s32 header,s32 unused,s32 prefix){
 u8 guard[112];VecCtx ctx;
 s32 allocated=result==0;
 s32 active=cleanup!=0; active|=allocated;
 s32 total,p,i;
 if(!result||header){
  total=n*size;
  if(!result){
   result=alloc_array(total,alloc,prefix);
   if(!result)goto finish;
  }
  {s32 err=record_array_size(result,total,n,prefix);if(err)goto finish;}
 }
if(active){
runtime_push_array_cleanup(guard,&ctx,1);
ctx.allocated=allocated;ctx.count=n;ctx.size=size;ctx.cleanup=cleanup;ctx.extra=extra;ctx.extra2=extra2;ctx.ptr=(s32)result;
}
if(ctor){
for(i=0,p=result;i<n;i++,p+=size) {
if(source==0)ctor(p,0,0,0,0,0,0,0,0);else ctor(p,source);
if(cleanup)ctx.done++;
if(source)source+=size;
}
}
if(active)runtime_exception_frame_head=*runtime_exception_frame_head;
finish:return result;
}
