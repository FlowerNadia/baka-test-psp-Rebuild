typedef struct {u8 p[0x444];s32 saved,a,b;} S299;
extern volatile S299 audio_manager;extern void audio_play_stream_from_bank(s32,s32,u16);extern void audio_play_stream_id(s32,u16,s32);
void audio_play_channel1(u16 n){audio_play_stream_from_bank(1,audio_manager.a,n);}
void voice_play_dialogue_id(u16 n){audio_play_stream_from_bank(2,audio_manager.b,n);}
void voice_play_dialogue_forced(u16 n){audio_manager.saved=audio_manager.b;audio_play_stream_id(2,n,1);}
void voice_play_primary_id(u16 n){audio_play_stream_from_bank(2,audio_manager.a,n);}