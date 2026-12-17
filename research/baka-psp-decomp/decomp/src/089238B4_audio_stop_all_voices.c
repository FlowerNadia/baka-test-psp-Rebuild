void audio_stop_voice(s32);void sceKernelSetEventFlag(s32,s32);
extern s32 audio_mixer_event_id,audio_mixer_voices[],gum_current_mode,gum_matrix_dirty_flags[];
typedef struct{u32 words[16];} Block;extern Block*gum_current_matrix;
void audio_stop_all_voices(void){s32 i;for(i=0;i<8;i++)audio_stop_voice(i);}
s32 audio_resume_voice(u32 n){s32*p=(s32*)((char*)audio_mixer_voices+(n<<6));s32 r=0x80440005;if(n<8){if(p[7])r=0;else{p[7]=1;sceKernelSetEventFlag(audio_mixer_event_id,1);r=0;}}return r;}
s32 audio_set_voice_volume_7bit(u32 n,s32 a,s32 b){s32 r=0x80440005;if(n<8){r=0x8044000A;if((u32)a<128){s32*p=(s32*)((char*)audio_mixer_voices+(n<<6));r=0x8044000A;if((u32)b<128){r=0;p[3]=(s32)(b<<12)/127;p[2]=(s32)(a<<12)/127;}}}return r;}
s32 gum_load_matrix(Block*p){*gum_current_matrix=*p;gum_matrix_dirty_flags[gum_current_mode]=1;return 1;}