extern void adxstmf_enter_noop(void),adxstmf_lock(void),adxstmf_unlock(void),adxstmf_leave_noop(void);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void adxstmf_open_range_async(void *p,s32 a,s32 b,s32 c,s64 size){
adxstmf_enter_noop();adxstmf_lock();
F(p,u8,0x49)=1;
F(p,s32,0x18)=(size+2047)/2048;
F(p,s64,0x10)=size;
F(p,s32,0x54)=a;F(p,s32,0x58)=b;F(p,s32,0xc)=c;
adxstmf_unlock();adxstmf_leave_noop();
}