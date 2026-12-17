extern struct{void*p[5];void(*f)(s32);}pad_api;
extern struct{void*p[18];s32(*up)(void*,s32,s32);s32(*down)(void*,s32,s32);}D_0893C00C;
extern u8 board_scene_state[];
extern struct{u8 p[0x234];u8*obj;}D_08B0FEF8;
extern s32 board_select_music_id(void);extern s32 audio_channel0_transition_step(u16,s32,s32,s32);
s32 battle_fade_out_step(void){u8 n;pad_api.f(0);n=D_0893C00C.down(board_scene_state+0x3e,8,0);n+=D_0893C00C.down((u8*)&D_08B0FEF8+8,8,0);n+=D_0893C00C.up(D_08B0FEF8.obj+0x24,8,255);n+=audio_channel0_transition_step(board_select_music_id(),0,256,255);return n==4;}