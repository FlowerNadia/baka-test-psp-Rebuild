extern s32 acs_default_server;
extern void acs_api_enter_stub(void),acs_api_leave_stub(void),acsvhl_disable(s32);
extern s32 acssvr_get_vhl(s32),ACSSVR_CreatSnd(s32,s32,s32,s32);
void acs_api_vhl_disable(void){acs_api_enter_stub();acsvhl_disable(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();}
s32 acs_create_sound(s32 a,s32 b,s32 c){s32 r;acs_api_enter_stub();r=ACSSVR_CreatSnd(acs_default_server,a,b,c);acs_api_leave_stub();return r;}
extern char D_0894A85C[];extern char *D_08ADAC5C;
extern void ACSSVR_Init(s32);
void acs_init(void){D_08ADAC5C=D_0894A85C;ACSSVR_Init(acs_default_server);}
typedef struct{ s8 pad,state; s16 pad2;void*handle;} AudioObj;
extern s32 adxsjd_get_loop_start_sample(void*),adxsjd_get_loop_end_sample(void*);
void adxt_read_loop_sample_bounds(AudioObj*a,s32*b,s32*c){if(a->state<2){if(b)*b=0;if(c)*c=0;}else{if(b)*b=adxsjd_get_loop_start_sample(a->handle);if(c)*c=adxsjd_get_loop_end_sample(a->handle);}}