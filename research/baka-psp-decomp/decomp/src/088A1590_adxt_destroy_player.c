typedef struct {char pad[0x10];s64 bytes;s32 sectors;} Reader;
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
void adxstmf_set_size_sectors(Reader*p,s32 n){adxstmf_enter_noop();p->sectors=n;((s32*)&p->bytes)[0]=n<<11;((s32*)&p->bytes)[1]=n>>21;adxstmf_leave_noop();}
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void);
extern void adxt_Destroy(s32),adx_report_error(char*),adxt_Stop(void*),adxt_start_decoder_sj(void*,void*),adxt_set_zero_skip_flag(void*,s32);
extern char D_0894A098[];
void adxt_destroy_player(s32 a){adx_enter_noop();adxt_Destroy(a);adx_leave_noop();}
void adxt_StartSj(char*p,void*q){adx_enter_noop();if((p==0)|(q==0)){adx_report_error(D_0894A098);}else{adxt_Stop(p);adx_lock_type_1();p[2]=3;adxt_start_decoder_sj(p,q);adxt_set_zero_skip_flag(p,1);adx_unlock_type_1();}adx_leave_noop();}
typedef struct V {void *pad[3];void (*destroy)(void*);} V;
typedef struct Ref {V*vt;} Ref;
typedef struct {s8 pad,state,mode,pad3;void *stream;u32 pad8;void*out;u32 pad10;Ref*ref;char pad18[0x5c];void*aux;char pad78[0x30];s8 flag;} Audio;
extern void adx_output_set_playback_mode(void*,s32),adx_output_set_silence_fill_mode(void*,s32),adxsjd_stop(void*),adxt_peak_stop(void*);
void adxt_stop_decoder_output(Audio*p){adx_enter_noop();adx_lock_type_1();adx_output_set_playback_mode(p->out,0);adx_output_set_silence_fill_mode(p->out,0);adxsjd_stop(p->stream);if(p->mode==2){Ref*r=p->ref;if(r){p->ref=0;r->vt->destroy(r);}}if(p->aux)adxt_peak_stop(p->aux);p->flag=0;p->ref=0;p->state=0;adx_unlock_type_1();adx_leave_noop();}
