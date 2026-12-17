typedef struct FState FState;
typedef s32 (*FCb)(s32,FState*,s32,s32,s64,s32);
struct FState { void *handle; s32 id,p8,state,pending,p14,error,p1c,context,p24; s64 limit,base; s32 size,chunk,amount,pos,p48,capacity; u8 *buffer; s8 failed,b55,b56,paused,b58,b59,b5a,b5b; FCb callback; s32 user; };
extern s32 cri_read_job_io_suspended;
extern s32 cri_io_start_read(void*,s32,s64,s64,void*,s64);
extern s32 cri_io_is_read_complete(void*,s32,s32*);
extern s32 cri_io_get_read_size(void*,s32,s64*);
static inline s32 mn(s32 a,s32 b){return a<b?a:b;}
static inline void fail(FState*s,s32 e){s->failed=1;s->error=e;s->state=3;}
s32 cri_read_job_transfer(FState *s) {
 s32 pending=s->pending;
 s64 offset,remain,result;
 s32 amount,err,done;
 if(pending==0 && !s->paused) {
 offset=s->base+s->pos;
 remain=s->limit-offset;
 remain=remain<0x7fffffffLL?remain:0x7fffffffLL;
 amount=mn(mn(s->size-s->pos,s->chunk),(s32)remain);
 s->amount=amount;
 if(!amount){s->state=3;return 1;}
 if(cri_read_job_io_suspended) return 0;
 if(s->callback) s->callback(s->user,s,3,s->context,offset,amount);
 err=cri_io_start_read(s->handle,s->id,offset,(s64)s->amount,s->buffer+s->pos,(s64)(s->capacity-s->pos));
 if(err){fail(s,err);return 0;}
 s->pending=1;pending=1;
 }
 if(pending==1) {
 cri_io_is_read_complete(s->handle,s->id,&done);
 if(done) {
 s->pending=0;
 cri_io_get_read_size(s->handle,s->id,&result);
 if(s->callback) s->callback(s->user,s,4,s->context,s->base+s->pos,(s32)result);
 if(result<0){fail(s,-1);return 0;}
 s->pos+=(s32)result;
 if(s->pos>=s->size || s->pos>=s->capacity || s->base+s->pos>=s->limit)s->state=3;
 }
 }
 return 0;
}