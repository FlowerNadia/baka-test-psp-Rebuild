extern struct {u8 pad[0x44];u32 bits;void *ctx;} D_08AE9C40;
extern void gu_set_context_state(void*,s32,s32,void*);
void gu_disable_state(s32 a){void *p=D_08AE9C40.ctx;gu_set_context_state(p,a,0,p);D_08AE9C40.bits &= ~(1<<a);}