typedef struct {u8 pad[0x60];u8 toggle,a,b,state;u32 pad64,pad68; s32 ready;} State;
extern State sprite_dialog_state;extern void sound_play_rotating_effect(s32,...);extern s32 sprite_dialog_allows_choice(u8);
s32 sprite_dialog_confirm(void){s32 r;if(sprite_dialog_allows_choice(sprite_dialog_state.state)){sound_play_rotating_effect(0);r=1;if(sprite_dialog_state.toggle)r=2;return r;}return 1;}
s32 sprite_dialog_cancel(void){if(!sprite_dialog_allows_choice(sprite_dialog_state.state))return 1;if(!sprite_dialog_state.ready)return 0;sound_play_rotating_effect(1);return 2;}
s32 sprite_dialog_toggle_choice(void){if(sprite_dialog_allows_choice(sprite_dialog_state.state)==1){u32 t=sprite_dialog_state.toggle^1;sprite_dialog_state.toggle=t;sound_play_rotating_effect(2,t);}return 0;}
