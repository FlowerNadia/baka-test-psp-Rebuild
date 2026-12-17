extern s32 adx_log_mode;
void libc_vsprintf(void *,s32,s32 *);void libc_printf(void *);
void adx_log_unless_mode_two(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h){char buf[128];s32 args[7];args[0]=b;args[1]=c;args[2]=d;args[3]=e;args[4]=f;args[5]=g;args[6]=h;if(adx_log_mode!=2){libc_vsprintf(buf,a,args);libc_printf(buf);}}
typedef struct StreamLocal StreamLocal;
typedef struct {void *pad[5];void (*reset)(void *);} StreamVtableLocal;
typedef struct {StreamVtableLocal * volatile vtable;} StreamObjectLocal;
struct StreamLocal {u8 pad0[2];u8 state;u8 pad3[13];s32 field10;StreamObjectLocal *obj;u8 pad18[38];s16 sector;u8 pad40[84];s32 decoder;};
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void adx_report_error(char *);extern char D_08949D18[],D_08949CE8[];
extern void lsc_set_seamless_loop(s32,s32),adxt_stop_decoder_output(StreamLocal *),adxt_start_decoder_sj(StreamLocal *,s32),lsc_set_min_buffer_bytes(s32,s32),lsc_start(s32),adxt_set_zero_skip(StreamLocal *,s32);
void adxt_SetSeamlessLp(StreamLocal *p,int v){adx_enter_noop();if(!p){adx_report_error(D_08949D18);}else{lsc_set_seamless_loop(p->decoder,v);}adx_leave_noop();}
void adxt_start_queue_internal(StreamLocal *p){s32 d=p->decoder;if(p){adxt_stop_decoder_output(p);adx_lock_type_1();p->state=4;adxt_start_decoder_sj(p,p->field10);p->obj->vtable->reset(p->obj);lsc_set_min_buffer_bytes(d,p->sector<<11);adx_unlock_type_1();lsc_start(d);adxt_set_zero_skip(p,1);}else adx_report_error(D_08949CE8);}
void adxt_start_queue(StreamLocal *p){s32 d;adx_enter_noop();d=p->decoder;if(p){adxt_stop_decoder_output(p);adx_lock_type_1();p->state=4;adxt_start_decoder_sj(p,p->field10);p->obj->vtable->reset(p->obj);lsc_set_min_buffer_bytes(d,p->sector<<11);adx_unlock_type_1();lsc_start(d);adxt_set_zero_skip(p,1);}else adx_report_error(D_08949CE8);adx_leave_noop();}
