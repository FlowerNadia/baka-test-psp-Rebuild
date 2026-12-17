typedef struct Obj6 Obj6;
typedef struct {void *pad[5];void(*release)(Obj6*);void *pad18[3];s32(*query)(Obj6*,s32);} V6;
struct Obj6{V6 *ops;};
typedef struct {s8 pad0,state,pad2,count;s32 decoder,handle,control,p10;Obj6*object;Obj6*children[8];s32 rate;u8 gap[0x24];s16 result,p62;s32 progress;s16 timer,idle;s8 p6c,mode,p6e[4],disabled;} Stream6;
extern s32 adxsjd_get_state(s32),adxsjd_get_decoded_samples(s32),adxstmf_get_state(s32);
extern void adx_output_set_playback_mode(s32,s32),adx_output_set_silence_fill_mode(s32,s32),adxsjd_stop(s32);
extern void adx_lock_type_1(void),adx_unlock_type_1(void),adxstmf_set_sector_position(s32,s32),adxstmf_start_read(s32),adxstmf_stop_sync(s32);
extern void adxt_start_decoder_sj(Stream6*,Obj6*),adxt_stop_player(Stream6*);
extern void adxt_check_stalls_and_recover(Stream6*);
static inline __attribute__((always_inline)) s32 recover6(Stream6*s){
 s32 i; Obj6 **p;
 u8 mode=s->mode;
 if((s8)mode==1)adxt_stop_player(s);
 else if((s8)mode==2){
 adx_lock_type_1();adx_output_set_playback_mode(s->control,0);adx_output_set_silence_fill_mode(s->control,0);adxsjd_stop(s->decoder);adx_unlock_type_1();
 if(s->handle){adxstmf_stop_sync(s->handle);s->object->ops->release(s->object);}
 adx_lock_type_1();
 for(i=0;i<s->count;i++)s->children[i]->ops->release(s->children[i]);
 if(s->handle){adxstmf_set_sector_position(s->handle,0);adxstmf_start_read(s->handle);}
 adxt_start_decoder_sj(s,s->object);adx_unlock_type_1();
 }
return (s8)s->mode;
}
void adxt_check_stalls_and_recover(Stream6*s){
 s32 state=s->state;
 if(state==3 && !s->disabled && adxsjd_get_state(s->decoder)!=3){
 s32 progress=adxsjd_get_decoded_samples(s->decoder);
 if(s->progress!=progress)s->timer=0;
 else {s->timer++;if(s->timer>s->rate*5)s->result=-2;}
 s->progress=progress;
 if(s->result){
 if((u8)(s->mode-1)<2)adxt_stop_player(s);
 if(s->mode){s->result=0;s->timer=0;}
 }
 }else s->timer=0;
 if((u32)(state-1)<3 && !s->disabled && adxsjd_get_state(s->decoder)!=3){
 s32 q=s->object?s->object->ops->query(s->object,1):0;
 if(q<64){
 s32 t=(u16)s->idle+1;s->idle=t;
 if(state==3){if(s->rate*5<(s16)t)s->result=-1;}else{if(s->rate*20<(s16)t)s->result=-1;}
 if(s->result && recover6(s)){s->result=0;s->idle=0;}
 }else s->idle=0;
 }else s->idle=0;
 if(s->handle && adxstmf_get_state(s->handle)==4){if(recover6(s)){s->result=0;s->idle=0;}}
}
