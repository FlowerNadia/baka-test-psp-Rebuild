typedef struct{u8 p0;s8 state;u8 pad[6];s32 h;void *p;u8 pad2[80];s16 err;u8 pad3[50];s32 h94;} ADX;
void adx_enter_noop(void);void adx_leave_noop(void);void adx_report_error(char*);
void adxt_service_playback(ADX*);void adxt_stat_decinfo(ADX*);void adxt_service_prebuffer(ADX*);void adxt_poll_ahx_callback(ADX*);
s32 adx_output_get_buffered_samples(void*);s32 adx_output_status_zero_stub(void*);void adx_output_set_playback_mode(void*,s32);void adx_output_set_silence_fill_mode(void*,s32);
s32 adxstmf_get_state(s32);s32 lsc_get_state(s32);
extern char D_0894A82C[];extern s32 D_08B161FC;
void adxt_ExecHndl(ADX *a){
 adx_enter_noop();
 if(!a){adx_report_error(D_0894A82C);}
 else{
 if(a->state==3)adxt_service_playback(a);
 else if(a->state==1)adxt_stat_decinfo(a);
 else if(a->state==2)adxt_service_prebuffer(a);
 else if(a->state==4){
 D_08B161FC=adx_output_get_buffered_samples(a->p);
 if(adx_output_status_zero_stub(a->p)!=2){adx_output_set_playback_mode(a->p,0);adx_output_set_silence_fill_mode(a->p,0);a->state=5;}
 }
 adxt_poll_ahx_callback(a);
 if(a->h && adxstmf_get_state(a->h)==4){a->err=-1;a->state=6;}
 if(a->h94 && lsc_get_state(a->h94)==3){a->err=-1;a->state=6;}
 }
 adx_leave_noop();
}