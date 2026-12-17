typedef struct {u8 pad[0x34];u16 val;u8 pad2[0xE];} Rec68;
extern volatile Rec68 audio_manager[];
u16 audio_channel_get_current_id(u8 a){switch(a<12){case 0:return 1;default:break;}return ((volatile Rec68 *)((u8 *)audio_manager + a*68))->val;}