extern s32 D_08AE579C;extern u8 pspm_buffer_slots[];extern void*memset(void*,s32,u32);
void pspm_buffer_pool_shutdown(void){if(--D_08AE579C==0)memset(pspm_buffer_slots,0,0x100);}
void pspm_buffer_pool_init(void){if(!D_08AE579C)memset(pspm_buffer_slots,0,0x100);D_08AE579C++;}
typedef struct {s8 pad,kind;s8 gap[22];s32 x,y;void*handle;s32 state;} Obj;
extern void rcv_start(void*),rcv_stop(void*),rcv_service_one(void*);extern s32 rcv_get_input_count(void*),rcv_get_output_count(void*);
void pspm_resampler_set_paused(Obj*p,s32 state){if(p->state!=state){if(!state){if(p->kind==1)rcv_start(p->handle);}else{if(p->kind==1)rcv_stop(p->handle);}}p->state=state;}
void pspm_resampler_update(Obj*p){if(p->kind==1){rcv_service_one(p->handle);p->x=rcv_get_input_count(p->handle);p->y=rcv_get_output_count(p->handle);}}