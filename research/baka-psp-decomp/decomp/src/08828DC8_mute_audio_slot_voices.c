typedef struct {s32 unk,type;u8 pad[16];s32 count;u8 tail[16];} Desc;
typedef struct {s32 handle;u8 pad[59];volatile u8 flag;u8 tail[4];} Active;
extern Desc audio_channel_configs[];extern Active audio_manager[];
extern s32 acs_api_sound_get_adxt(s32,s32);extern void adxt_set_output_pan(s32,s32,s32);
void mute_audio_slot_voices(s32 a){s32 n=a&255,i;Desc *p;Active *q;if(n<12){p=&audio_channel_configs[n];if(p->type==2 && (q=(Active*)((s32)audio_manager+n*68),q->flag==0)){i=0;if(i<p->count+1)do{s32 h=acs_api_sound_get_adxt(q->handle,i);adxt_set_output_pan(h,0,-128);adxt_set_output_pan(h,1,-128);i++;}while(i<((volatile Desc*)p)->count+1);}else{i=0;if(i<p->count+1){q=(Active*)((s32)audio_manager+n*68);do{adxt_set_output_pan(acs_api_sound_get_adxt(q->handle,i),0,-128);i++;}while(i<((volatile Desc*)p)->count+1);}}}}
