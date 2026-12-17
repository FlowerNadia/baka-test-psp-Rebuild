extern u8 dialogue_script_state[];
extern void slot_set_deferred_draw_mode(s32);
extern void slots_set_force_image_refresh(s32);
extern s32 script_op_move_toward_target(s32,s32);
s32 script_op_select_effect_preset(u16 a) {
s32 ret=1;
switch(a) {
case 1: slot_set_deferred_draw_mode(1); dialogue_script_state[0x1A0]=0; dialogue_script_state[0xC7B]=0; break;
case 2: slots_set_force_image_refresh(1); dialogue_script_state[0x1A0]=0; dialogue_script_state[0xC7B]=0; break;
case 3: slot_set_deferred_draw_mode(1); dialogue_script_state[0x1A0]=0; dialogue_script_state[0xC7B]=ret; break;
case 4: dialogue_script_state[0x1A0]=3; dialogue_script_state[0xC7B]=5; break;
case 5: if(script_op_move_toward_target(32,1)) {dialogue_script_state[0x1A0]=0; dialogue_script_state[0xC7B]=6; return ret;} return 0;
case 6: dialogue_script_state[0x1A0]=3; dialogue_script_state[0xC7B]=7; break;
default: slot_set_deferred_draw_mode(0); slots_set_force_image_refresh(0); dialogue_script_state[0x1A0]=0; dialogue_script_state[0xC7B]=0; break;
} return ret;
}