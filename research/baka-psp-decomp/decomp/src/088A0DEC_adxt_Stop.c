typedef struct StopRef StopRef;
typedef struct {void *pad[3]; void (*destroy)(StopRef*); void *pad10; void (*stop)(StopRef*);} StopV;
struct StopRef{StopV*vt;};
typedef struct {s8 pad,state,mode,pad3;void *stream;void *input;void*out;u32 pad10;StopRef*ref;char pad18[0x5c];void*aux;char pad78[0x1c];void*decoder;char pad98[0x10];s8 flag;} StopAudio;
extern void adx_output_set_playback_mode(void*,s32),adx_output_set_silence_fill_mode(void*,s32),adxsjd_stop(void*),adxt_peak_stop(void*);
extern void adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*),adxstmf_close_async(void*),lsc_stop(void*);
extern char D_0894A018[];
void adxt_Stop(StopAudio*p){
 if(!p){adx_report_error(D_0894A018);return;}
 if(p->input)adxstmf_close_async(p->input);
 if(p->mode==4){
 lsc_stop(p->decoder);
 if(p->ref)p->ref->vt->stop(p->ref);
 }
 adx_lock_type_1();
 adx_output_set_playback_mode(p->out,0);
 adx_output_set_silence_fill_mode(p->out,0);
 adxsjd_stop(p->stream);
 if(p->mode==2){StopRef*r=p->ref;if(r){p->ref=0;r->vt->destroy(r);}}
 if(p->aux)adxt_peak_stop(p->aux);
 p->ref=0;
 p->state=0;
 p->flag=0;
 adx_unlock_type_1();
}