typedef struct {u8 pad[0x1f9];u8 phase;u8 p[2];u16 speed;s16 delta;} Bounce;
extern Bounce dialogue_script_state;
extern s32 slot_get_selected_bank(s32);
extern void slot_draw_image_layer(s32,s32,s32,s16,s32);
void screen_effect_draw_horizontal_echo(void) {
 if(dialogue_script_state.delta>0) {
 dialogue_script_state.phase+=dialogue_script_state.delta;
 if(dialogue_script_state.phase>=76) dialogue_script_state.delta=-dialogue_script_state.delta;
 } else if(dialogue_script_state.delta<0) {
 dialogue_script_state.phase+=dialogue_script_state.delta;
 if(dialogue_script_state.phase<=0) dialogue_script_state.delta=-dialogue_script_state.delta;
 } else dialogue_script_state.delta=dialogue_script_state.speed>>4;
 slot_draw_image_layer(1,slot_get_selected_bank(1),128,(s32)dialogue_script_state.phase/8,0);
 slot_draw_image_layer(1,slot_get_selected_bank(1),128,-(s32)dialogue_script_state.phase/8,0);
 slot_draw_image_layer(2,slot_get_selected_bank(2),255,0,0);
 slot_draw_image_layer(2,slot_get_selected_bank(2),128,(s32)dialogue_script_state.phase/8,0);
 slot_draw_image_layer(2,slot_get_selected_bank(2),128,-((s32)dialogue_script_state.phase/8),0);
}