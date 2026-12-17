/* Correct cfg330/value338 offsets. Volatile state enforces stores and final nop; integer address addition should materialize base before stride computation. */
typedef struct {volatile s32 handle;u8 pad[64];} Rec;
typedef struct {Rec rec[12];u16 *cfg;s32 pad2; s32 value;u8 gap[0x441-0x33c];u8 state,flag;u8 gap2[9];s32 mode;} State;
extern volatile State audio_manager;
extern void acs_destroy_sound(s32);
extern void audio_setup_channel(u8,s32);
void audio_set_secondary_resident_bank(s32 a,u8 b){audio_manager.value=a;audio_manager.state=8;audio_manager.flag=b;}
void audio_select_second_stream_bank(u8 a){if(a<2){audio_manager.mode=a;return;}audio_manager.mode=audio_manager.cfg[1];}
void audio_destroy_channel_handle(u8 a){if(a<12){if((*(volatile s32 *)((s32)&audio_manager+(s32)a*68)))acs_destroy_sound((*(volatile s32 *)((s32)&audio_manager+(s32)a*68)));}}
void audio_recreate_channel(u8 a){if(a<12){if((*(volatile s32 *)((s32)&audio_manager+(s32)a*68)))audio_setup_channel(a,1);}}
