extern u8 board_scene_state[320]; extern void sound_play_rotating_effect(s32); extern s32 board_cpu_delay_elapsed(s32); extern s32 board_cpu_choose_turn_action_tick(u8); extern s32 board_command_is_enabled(s32);
s32 board_command_cpu_step(void) {
union {s32 i;f32 f;} result;result.f=0.0f; s32 selected=0;
switch(board_scene_state[0x34]) {
case 0:result.i=board_cpu_choose_turn_action_tick(board_scene_state[0x46]);
if(result.i != -1) { result.i &= 0xFF; selected=0; if(board_command_is_enabled(result.i)) selected=result.i;
board_scene_state[0x35]=selected; board_scene_state[0x34]++; } break;
case 1:if(board_scene_state[0x29]==board_scene_state[0x35]) { sound_play_rotating_effect(0); board_scene_state[0x34]++; }
else if(board_cpu_delay_elapsed(10)) { sound_play_rotating_effect(2);
if((s8)(board_scene_state[0x29]-board_scene_state[0x35])>0) board_scene_state[0x29]=(u8)(board_scene_state[0x29]-1);
else board_scene_state[0x29]=(u8)(board_scene_state[0x29]+1);
} break;
default: board_scene_state[0x34]=0; board_scene_state[0x35]=0; return 1;
} return 0; }
