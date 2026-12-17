typedef struct {void*unused[4];u32(*poll)(s32);} PollTable;
typedef struct {u32 mask;u16 flags;s16 timer;} WaitState;
extern PollTable pad_api;extern WaitState audio_wait_state;
extern s32 audio_channel_is_idle(s32);extern void voice_stop_dialogue(void);extern void audio_stop_channel(s32);
s32 audio_wait_poll(void) {
 s32 ready=0;u8 total=0,done=0;s16 timer;
 if(pad_api.poll(0)&audio_wait_state.mask) {
 audio_wait_state.timer=0;ready=1;
 } else {
 if(audio_wait_state.flags&1){if(audio_channel_is_idle(2))done++;total++;}
 if(audio_wait_state.flags&2){if(audio_channel_is_idle(3))done++;total++;}
 if(audio_wait_state.flags&8){if(audio_channel_is_idle(7))done++;total++;}
 if(audio_wait_state.flags&16){if(audio_channel_is_idle(11))done++;total++;}
 if(done>=total)ready=1;
 }
 if(--audio_wait_state.timer<0)audio_wait_state.timer=0;
 if(ready && audio_wait_state.timer<=0){
 audio_wait_state.timer=0;
 if(audio_wait_state.flags&1)voice_stop_dialogue();
 if(audio_wait_state.flags&2)audio_stop_channel(3);
 if(audio_wait_state.flags&8)audio_stop_channel(7);
 if(audio_wait_state.flags&16)audio_stop_channel(11);
 return 1;
 }
 return 0;
}