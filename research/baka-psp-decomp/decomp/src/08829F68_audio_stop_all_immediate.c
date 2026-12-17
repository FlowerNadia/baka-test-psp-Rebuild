/* identical to audio_stop_all_channels (matched), with its names changed by decompdecomp */
typedef struct {s32 handle;u8 pad[0x30];volatile u16 a,b;u8 tail[12];} R29;
extern R29 audio_manager[];
extern void audio_stop_channel_immediate(u8);
extern void acs_api_sound_set_fade_out_duration(s32,s32);
void audio_stop_all_immediate(void){s32 i=0;do{volatile s32 saved=i;audio_stop_channel_immediate((u8)i);i=saved+1;}while(i<12);}
void audio_stop_channel_immediate(u8 i){if(i<12){volatile u8 saved=i;acs_api_sound_set_fade_out_duration(*(s32*)((char*)audio_manager+(s32)i*68),0);audio_stop_channel_immediate(saved);}}
void audio_stop_channel0_if_set(void){if(audio_manager[0].a!=0xffff||audio_manager[0].b!=audio_manager[0].a)audio_stop_channel_immediate(0);}
void audio_stop_channel1_if_set(void){if(audio_manager[1].a!=0xffff||audio_manager[1].b!=audio_manager[1].a)audio_stop_channel_immediate(1);}
