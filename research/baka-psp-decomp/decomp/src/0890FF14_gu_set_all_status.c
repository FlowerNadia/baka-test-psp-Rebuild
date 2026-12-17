typedef struct{char pad[0x44];u32 flags;void*state;} GuGlobal;
extern GuGlobal D_08AE9C40;
extern void gu_set_context_state(void*,s32,s32);
void gu_set_all_status(u32 a){s32 i;for(i=0;i<22;i++){if((a>>i)&1){gu_set_context_state(D_08AE9C40.state,i,1);D_08AE9C40.flags|=1<<i;}else{gu_set_context_state(D_08AE9C40.state,i,0);D_08AE9C40.flags&=~(1<<i);}}}
