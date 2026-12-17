typedef struct {u8 pad[0x44];u32 flags;void *ctx;} GUState;
extern GUState D_08AE9C40;
extern void gu_set_context_state(void*,s32,s32);
void gu_set_status(s32 x,s32 on){
    if(on){
        gu_set_context_state(D_08AE9C40.ctx,x,1);
        D_08AE9C40.flags|=1<<x;
    }else{
        gu_set_context_state(D_08AE9C40.ctx,x,0);
        D_08AE9C40.flags&=~(1<<x);
    }
}
