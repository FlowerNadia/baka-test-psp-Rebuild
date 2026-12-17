typedef struct {s32 a,b,c,d;u8 pad[48];} AudioChan;
extern AudioChan audio_mixer_voices[];
s32 audio_get_voice_volume_7bit(u32 channel,s32*out1,s32*out2) {
s32 n;
if(channel>=8)return 0x80440005;
if(!out1)return 0x8044000a;
if(!out2)return 0x8044000a;
n=audio_mixer_voices[channel].c;
if(n>0){if(n>=128)*out1=(n-1)/32;else *out1=n/32;}else *out1=0;
n=audio_mixer_voices[channel].d;
if(n>0){if(n>=128)*out2=(n-1)/32;else *out2=n/32;}else *out2=0;
return 0;
}