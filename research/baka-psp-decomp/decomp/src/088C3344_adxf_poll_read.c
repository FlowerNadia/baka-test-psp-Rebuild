typedef struct AdxfObj AdxfObj;
typedef struct {void *a,*b,*c;void (*release)(AdxfObj*);} AdxfVtable;
struct AdxfObj {AdxfVtable *vt;};
typedef struct {s8 pad,state,keep,pending;void *handle;AdxfObj *obj;s32 size,pos,limit,x18,delta;void *context,*arg;} AdxfPoll;
extern s32 D_08B23A9C;
s32 adxstmf_get_state(void*);
s32 adxstmf_is_open_ready(void*);
s32 adxstmf_get_sector_position(void*);
s32 adxstmf_get_size_sectors(void*);
void adxf_noop(void*,void*);
static inline void release_poll(AdxfPoll *p){
if(p->obj && !p->keep){
AdxfObj *o;
if(D_08B23A9C==1)adxf_noop(p->context,p->arg);
o=p->obj;p->obj=0;o->vt->release(o);
}
}
void adxf_poll_read(AdxfPoll *p){
if(adxstmf_get_state(p->handle)==4){release_poll(p);p->state=4;return;}
if(p->state==2){
if(p->size==0xfffff && adxstmf_is_open_ready(p->handle) && p->limit>=adxstmf_get_size_sectors(p->handle)){
p->state=3;release_poll(p);return;
}
p->state=adxstmf_get_state(p->handle);
p->delta=adxstmf_get_sector_position(p->handle)-p->pos;
if((u8)(p->state-3)<2){p->pos+=p->delta;release_poll(p);}
}
if(p->pending==1 && adxstmf_get_state(p->handle)==1){
p->delta=adxstmf_get_sector_position(p->handle)-p->pos;
release_poll(p);p->state=1;p->pending=0;
}
}