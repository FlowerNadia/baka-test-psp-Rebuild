typedef struct { u8 pad0; u8 state; u8 pad2[2]; void *handle; s32 pad8; void *child; u8 pad10[0x32]; s16 v42,v44; u8 pad46[0x4A]; s32 v90; } Obj;
extern s32 adxt_decode_info_callback,D_08B161FC;
extern s32 adx_output_get_buffered_samples(void *),adx_output_status_zero_stub(void *);
extern void adx_output_set_playback_mode(void *,s32),adx_output_set_silence_fill_mode(void *,s32);
extern s32 adxsjd_get_channel_count(void *);
extern void adxt_set_output_pan(Obj *,s32,s32);
extern s32 adxsjd_get_loop_start_sample(void *),adxsjd_get_loop_start_byte(void *),adxsjd_get_loop_end_sample(void *);
extern void adxsjd_save_history_and_key(void *);
extern void adxsjd_set_segment_samples(void *,s32),adxsjd_set_sample_limit(void *,s32),adxsjd_set_segment_bytes(void *,s32),adxsjd_set_sample_position(void *,s32);
extern void adxt_trap_entry(void);
extern void adxsjd_set_sample_limit_callback(void *,void (*)(void),void *);
s32 adxt_exchange_decode_info_callback(s32 a) { s32 old=adxt_decode_info_callback; adxt_decode_info_callback=a; return old; }
void adxt_service_output_stop(Obj *a) { D_08B161FC=adx_output_get_buffered_samples(a->child); if(adx_output_status_zero_stub(a->child)!=2) {adx_output_set_playback_mode(a->child,0);adx_output_set_silence_fill_mode(a->child,0);a->state=5;} }
void adxt_apply_saved_pan(Obj *a) { if(adxsjd_get_channel_count(a->handle)!=1) {adxt_set_output_pan(a,0,a->v42);adxt_set_output_pan(a,1,a->v44);} else {adxt_set_output_pan(a,0,a->v42);} }
void adxt_begin_loop_segment(Obj *a) { void *h=a->handle; s32 x=adxsjd_get_loop_start_sample(h); s32 y=adxsjd_get_loop_start_byte(h); s32 z=adxsjd_get_loop_end_sample(h); s32 d; adxsjd_save_history_and_key(h);adxsjd_set_segment_samples(h,0);d=z-x;a->v90=d;adxsjd_set_sample_limit(h,d);adxsjd_set_segment_bytes(h,y);adxsjd_set_sample_position(h,x);adxsjd_set_sample_limit_callback(h,adxt_trap_entry,a); }