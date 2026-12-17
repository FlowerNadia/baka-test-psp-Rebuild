typedef struct Stream Stream;
typedef struct StreamOps {void *pad[5];void (*reset)(Stream*);void (*get)(Stream*,s32,s32,void*);void (*put)(Stream*,s32,void*);void *pad20;s32 (*length)(Stream*,s32);} StreamOps;
struct Stream {StreamOps *ops;};
typedef struct {u8 a,state,count,pad;Stream *a_streams[2];Stream *b_streams[2];s32 flags[6];s32 tail;} Owner;
extern void *memset(void*,s32,u32);
void stream_owner_clear_buffers(Owner *__restrict p){s32 i;struct {void *data;s32 size;} buf;Stream *st;
{s32 n=(s8)p->count;s32 *q;i=0;if(n>0){s32 r;q=p->flags;r=n&3;if(__builtin_expect(n>=2,0)){if(r==0)goto bulk;if(__builtin_expect(r<2,1))goto one;if(r>=3){*q=0;i=1;q++;}*q=0;i++;q++;goto one;}one:i++;*q=0;q++;if(i>=n)goto cleared;bulk:do{*q=0;q++;*q=0;q++;*q=0;q++;*q=0;q++;i+=4;}while(i<n);goto cleared;}}cleared:;
p->tail=0;
for(i=0;i<(s8)p->count;i++){st=p->a_streams[i];st->ops->reset(st);st->ops->get(st,0,st->ops->length(st,0),&buf);memset(buf.data,0,buf.size);st->ops->put(st,0,&buf);}
for(i=0;i<(s8)p->count;i++){st=p->b_streams[i];st->ops->reset(st);st->ops->get(st,0,st->ops->length(st,0),&buf);memset(buf.data,0,buf.size);st->ops->put(st,0,&buf);}
p->state=2;}
