typedef struct {s8 state,kind;u8 a[0x47];s8 busy;u8 b[3];s8 ready;u8 c[0x1a];} ItemF3;
extern ItemF3 adxstmf_stream_pool[40];
extern s32 adxstmf_read_service_guard;
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
extern s32 svm_try_set_flag(s32*);
extern void adxstmf_seek_and_read(ItemF3*);
void adxstmf_service_all_reads(void){ItemF3*p,*end;s32 one,two;adxstmf_enter_noop();if(svm_try_set_flag(&adxstmf_read_service_guard)){
p=adxstmf_stream_pool;one=1;two=2;end=p+40;do{
if(p->state==one && p->kind==two && p->ready==one && p->busy==0)adxstmf_seek_and_read(p);
{ItemF3*q=p+1;if(q->state==one && q->kind==two && q->ready==one && q->busy==0)adxstmf_seek_and_read(q);}
{ItemF3*q=p+2;if(q->state==one && q->kind==two && q->ready==one && q->busy==0)adxstmf_seek_and_read(q);}
{ItemF3*q=p+3;if(q->state==one && q->kind==two && q->ready==one && q->busy==0)adxstmf_seek_and_read(q);}
{ItemF3*q=p+4;if(q->state==one && q->kind==two && q->ready==q->state && q->busy==0)adxstmf_seek_and_read(q);}
p+=5;
}while((s32)p<(s32)end);adxstmf_read_service_guard=0;}adxstmf_leave_noop();}