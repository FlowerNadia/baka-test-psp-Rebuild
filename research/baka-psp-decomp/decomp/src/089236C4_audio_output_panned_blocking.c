/* identical to audio_output_panned_channel (matched), with its names changed by decompdecomp */
extern s32 audio_output_channel_ids[],audio_mixer_state,audio_mixer_channel_id,audio_mixer_adpcm_scratch_ptr,audio_mixer_pcm_scratch_ptr;
extern s32 sceAudioOutputPannedBlocking(s32,u32,u32,const void*),sceAudioChangeChannelVolume(s32,u32,u32),sceAudioChRelease(s32);
extern char audio_mixer_voices[];
s32 audio_output_panned_blocking(u32 ch,u32 l,u32 r,const void*p){if(ch>=4)return 0x80440010;if(l>0x8000)return 0x8044000A;if(r>0x8000)return 0x8044000A;return sceAudioOutputPannedBlocking(audio_output_channel_ids[ch],l,r,p);}
s32 audio_set_channel_volume(u32 ch,u32 l,u32 r){if(ch>=4)return 0x80440010;if(l>0x8000)return 0x8044000A;if(r>0x8000)return 0x8044000A;return sceAudioChangeChannelVolume(audio_output_channel_ids[ch],l,r);}
s32 audio_release_channels(void){s32 v=0x80440002;if(audio_mixer_state==1){sceAudioChRelease(audio_mixer_channel_id);sceAudioChRelease(audio_output_channel_ids[0]);sceAudioChRelease(audio_output_channel_ids[1]);sceAudioChRelease(audio_output_channel_ids[2]);audio_mixer_state=0;audio_mixer_adpcm_scratch_ptr=0;audio_mixer_pcm_scratch_ptr=0;v=0;}return v;}
typedef struct{u32 pad[6];union{u32 word;struct{u32 low:8;u32 high:24;}bits;}v;u8 rest[36];} Audio;
s32 audio_set_voice_playback_mode(u32 a,s32 b){s32 v=0x80440005;if(a<8){v=0x80440008;if((u32)(b-1)<2){Audio*p=(Audio*)audio_mixer_voices+a;v=0;u32 n=p->v.word;union{u32 w;struct{u32 low:8;u32 high:24;}bits;}x;x.w=n;x.bits.low=0;p->v.word=x.w|b;}}return v;}
