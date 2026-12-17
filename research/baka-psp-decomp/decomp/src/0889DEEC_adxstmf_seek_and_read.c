typedef struct Chunk {void *data; s32 size;} Chunk;
typedef struct Stream Stream;
typedef struct StreamOps {void *p[6];void (*get)(Stream*,s32,s32,Chunk*);void (*put)(Stream*,s32,Chunk*);void (*take)(Stream*,s32,Chunk*);s32 (*query)(Stream*,s32);} StreamOps;
struct Stream{StreamOps *ops;};
typedef struct Obj {s8 used,state,busy,pad; Stream *stream;void *io;u8 *base;s32 x10,x14,total,chunk,limit,done;Chunk buf;s32 block,bound,bytes;void (*callback)(void*);void *user;s32 cap;s8 flag48;u8 pad49[3];s8 flag4c;u8 pad4d[3];s32 retries,x54,x58,pos;u32 max;} Obj;
extern s32 cvfs_get_status(void*);extern void adxstmf_lock(void);extern void adxstmf_unlock(void);extern s32 cvfs_is_retry_available(void*);
extern void sj_split_chunk(Chunk*,s32,Chunk*,Chunk*);
extern void cvfs_seek(void*,void*,s32);extern s32 cvfs_request_read(void*,s32,void*);
extern s32 adxstmf_retry_limit,adxstmf_invalid_sj_count;
static __inline__ void retry(Obj *p){
 if(!cvfs_is_retry_available(p->io) || (adxstmf_retry_limit>=0 && p->retries>=adxstmf_retry_limit))p->state=4;
 else if(p->retries!=0x7fffffff)p->retries++;
}
#define MIN(a,b) ((a)>(b)?(b):(a))
void adxstmf_seek_and_read(Obj *p){
 Chunk part,rest;
 Stream *s=p->stream;
 s32 status=cvfs_get_status(p->io);
 adxstmf_lock();
 {s8 busy=p->busy;
 if(busy==1){
 if(status==busy){
 s32 bytes;
 p->busy=0;adxstmf_unlock();
 bytes=p->done<<11;
 sj_split_chunk(&p->buf,bytes,&part,&rest);
 s->ops->take(s,1,&part);s->ops->put(s,0,&rest);
 {s32 pos=p->pos+p->done;p->bytes+=bytes;p->pos=pos;}p->buf.data=0;p->buf.size=0;
 {s32 total=p->total;
 if(p->pos==p->bound && p->callback)p->callback(p->user);
 if(p->pos>=total || (((u32)p->bytes>>11)>=p->max && p->max<=0xffffe))p->state=3;
 p->retries=0;
 }
 }else if(status==3){
 p->busy=0;adxstmf_unlock();
 s->ops->put(s,0,&p->buf);
 p->buf.data=0;p->buf.size=0;
 retry(p);
 }else adxstmf_unlock();
 }else adxstmf_unlock();
 }
 if(p->state==4)return;
 adxstmf_lock();
 if(!p->busy){
 Chunk *buf=&p->buf;
 p->busy=1;p->buf.data=0;p->buf.size=0;adxstmf_unlock();
 if(p->flag48==1||p->flag4c==1){p->busy=0;return;}
 if(!p->total){*(volatile s8*)&p->state=3;*(volatile s8*)&p->busy=0;*(volatile s32*)&p->done=0;return;}
 if(!s||!s->ops){p->busy=0;adxstmf_invalid_sj_count++;return;}
 if(p->cap-s->ops->query(s,0)<p->limit){
 s->ops->get(s,0,p->chunk,&rest);
 {status=rest.size/2048;status=MIN(p->bound-p->pos,status);
 status=MIN(p->total-p->pos,status);status=MIN(p->block,status);
 cvfs_seek(p->io,p->base+p->pos,0);
 if(p->max!=0xfffff){s32 remain=p->max-p->bytes/2048;status=MIN(remain,status);}
 p->done=cvfs_request_read(p->io,status,rest.data);
 p->buf.data=rest.data;p->buf.size=rest.size;
 if(p->done<=0){
 s->ops->put(s,0,buf);p->buf.data=0;p->buf.size=0;p->busy=0;
 status=cvfs_get_status(p->io);
 if(status==3)retry(p);
 }
 }
 }else{p->busy=0;}
 }else adxstmf_unlock();
}