extern s32 (*pad_api[])(s32);extern u8 board_scene_state[];extern void sound_play_rotating_effect(s32);extern void board_options_dispatch(s32);extern void cursor_step_wrap(void*,s32,s32,s32);
s32 board_options_poll(void){s32 a=pad_api[3](0),b=pad_api[4](0);
if(board_scene_state[0x2f]!=0){board_options_dispatch(b);return 0;}
{
if(a&0x40){sound_play_rotating_effect(2);cursor_step_wrap(board_scene_state+0x1f,1,6,1);}
else if(a&0x10){sound_play_rotating_effect(2);cursor_step_wrap(board_scene_state+0x1f,-1,6,1);}
else if(b&0x2000){sound_play_rotating_effect(0);board_scene_state[0x2f]=1;}
else if(b&0x4000){sound_play_rotating_effect(1);board_scene_state[0x27]=0;return 2;}
return 0;
}
}