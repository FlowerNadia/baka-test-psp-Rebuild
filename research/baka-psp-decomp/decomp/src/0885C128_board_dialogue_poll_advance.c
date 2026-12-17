extern s32 (*pad_api[])(s32);
extern struct{u8 p[0x28];u8 enabled;u8 pad;s16 timer;} board_reaction_state;
extern s32 msg_voice_slots_finished(void);
s32 board_dialogue_poll_advance(void){s32 t;if(!(pad_api[5](0)&0x200)){if(!(pad_api[4](0)&0x2000)){if(board_reaction_state.enabled){t=board_reaction_state.timer-1;board_reaction_state.timer=t;if((s16)t<0){board_reaction_state.timer=0;if(msg_voice_slots_finished()){board_reaction_state.timer=90;return 1;}}}return 0;}board_reaction_state.timer=90;return 1;}return 1;}