typedef struct { void *pad[5]; void (*reset)(void*); } StreamVT;
typedef struct { StreamVT *vtable; } StreamObj;
typedef struct {u8 pad0[2];u8 state;u8 pad3[13];s32 field10;StreamObj *obj;u8 pad18[38];s16 sector;u8 pad40[84];s32 decoder;} Stream;
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern char D_08949CE8[],D_0894A3F8[],D_0894A424[];
extern void adxt_stop_decoder_output(Stream*),adxt_start_decoder_sj(Stream*,s32),lsc_set_min_buffer_bytes(s32,s32),lsc_start(s32),adxt_set_zero_skip(Stream*,s32);
void adxt_start_queue(Stream *p){s32 d;adx_enter_noop();d=p->decoder;if(p){adxt_stop_decoder_output(p);adx_lock_type_1();p->state=4;adxt_start_decoder_sj(p,p->field10);p->obj->vtable->reset(p->obj);lsc_set_min_buffer_bytes(d,p->sector<<11);adx_unlock_type_1();lsc_start(d);adxt_set_zero_skip(p,1);}else adx_report_error(D_08949CE8);adx_leave_noop();}
void adxt_set_error_recovery_mode(s8 *p,s32 a){adx_enter_noop();p[0x6d]=a;adx_leave_noop();}
s32 adxt_IsCompleted(s8 *p){s32 r=-1;adx_enter_noop();if(p)r=(u32)(p[1]-1)>=4;else adx_report_error(D_0894A3F8);adx_leave_noop();return r;}
s32 adxt_GetErrCode(s16 *p){s32 r=-1;adx_enter_noop();if(p)r=p[0x30];else adx_report_error(D_0894A424);adx_leave_noop();return r;}