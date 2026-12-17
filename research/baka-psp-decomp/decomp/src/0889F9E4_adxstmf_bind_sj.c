typedef struct Stream Stream;typedef struct{void*pad[9];s32(*size)(Stream*,s32);} StreamVtable;struct Stream{StreamVtable*vt;};
typedef struct{u8 pad[4];Stream*stream;u8 pad8[0x14];s32 a,b;u8 pad24[0x20];s32 total;} Reader8;
extern s32 adxstmf_enter_noop(void),adxstmf_leave_noop(void),adxstmf_lock(void);extern void adxstmf_unlock(void);
s32 adxstmf_bind_sj(Reader8*p,Stream*s){s32 a;adxstmf_enter_noop();p->stream=s;adxstmf_lock();a=s->vt->size(s,0);p->total=a+s->vt->size(s,1);adxstmf_unlock();p->a=p->total;p->b=p->total;return adxstmf_leave_noop();}