extern s32 cri_hook_extension_ptr,cri_loader_event_callback,cri_loader_event_user;
extern char D_08953B8C[];
typedef struct {char pad[0x90];s32 handle;char pad94[8];s32 state;char padA0[0x19];s8 flag;} Obj;
extern void cri_loader_set_state_atomic(Obj*,s32);
extern void cri_read_job_request_cancel(s32,s32);
extern void cri_report_error_code(s32,char*,s32);
s32 cri_get_hook_extension(void){return cri_hook_extension_ptr;}
s32 cri_loader_cancel_internal(Obj*p){s32 t=p->state;if(t!=1)cri_loader_set_state_atomic(p,0);else{cri_read_job_request_cancel(p->handle,0);p->flag=t;}return 0;}
s32 cri_loader_set_event_callback(s32 a,s32 b){cri_loader_event_callback=a;cri_loader_event_user=b;return 0;}
s32 cri_loader_get_status(Obj*p,s32*out){s32 local; s32 r=0; s32 t;out=out?out:&local;*out=3;if(p){t=p->state;if((u32)(t-2)<2)t=p->flag?0:t;*out=t;}else{cri_report_error_code(0,D_08953B8C,-2);r=-2;}return r;}