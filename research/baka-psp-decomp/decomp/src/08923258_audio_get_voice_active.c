typedef struct { s32 pad[7]; s32 v; s32 pad2[8]; } Slot;
extern Slot audio_mixer_voices[];
s32 audio_get_voice_active(u32 i){
  s32 r = 0x80440005;
  if (i < 8) r = audio_mixer_voices[i].v;
  return r;
}
