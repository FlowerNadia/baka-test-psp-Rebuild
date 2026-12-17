typedef struct Extra { u8 pad[0x28]; void *resource; } Extra;
typedef struct Obj4 { u8 pad0; s8 state,kind; u8 pad3; void *handle; void *resource; void *child; u8 pad10[0x32]; s16 v42,v44; u8 pad46[0x1A]; s16 v60; u8 pad62[0x32]; Extra *extra; } Obj4;
extern s32 adxsjd_get_channel_count(void *),adxstmf_get_state(void *),lsc_get_state(void *),adxstmf_is_read_busy(void *);
extern s32 adxt_GetStat(Obj4 *);
extern void adxsjd_call_ahx_callback(void *),adx_enter_noop(void),adx_leave_noop(void);
extern void adxt_set_output_pan(Obj4 *,s32,s32);
void adxt_apply_saved_pan(Obj4 *a) { if(adxsjd_get_channel_count(a->handle)!=1) {adxt_set_output_pan(a,0,a->v42);adxt_set_output_pan(a,1,a->v44);} else {adxt_set_output_pan(a,0,a->v42);} }
void adxt_poll_ahx_callback(Obj4 *a) { if(a->resource && adxt_GetStat(a)) { switch(a->kind) {case 0:case 1: if(adxstmf_get_state(a->resource)!=3) break; case 2:adxsjd_call_ahx_callback(a->handle);break;case 3:case 4:break;} } }
void adxt_check_stream_errors(Obj4 *a) { if(a->resource && adxstmf_get_state(a->resource)==4) {a->v60=-1;a->state=6;} if(a->extra && lsc_get_state(a->extra)==3) {a->v60=-1;a->state=6;} }
s32 adxt_is_stream_read_busy(Obj4 *a) { s32 result=0; adx_enter_noop(); if(a) {if(a->resource) result=adxstmf_is_read_busy(a->resource); else if(a->extra && a->extra->resource) result=adxstmf_is_read_busy(a->extra->resource);} adx_leave_noop(); return result; }
