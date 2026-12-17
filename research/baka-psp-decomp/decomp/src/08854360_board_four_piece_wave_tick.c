typedef struct { u8 state,timer; u16 choice; u8 rest[48]; } State54360;
extern State54360 board_four_piece_wave_state;
extern u8 board_player_table[],board_event_overlay_state[];
extern struct { u8 pad[76]; s32 (*query)(u16*,s32,s32); } D_0893C00C;
extern u8 *board_get_turn_info(void);
extern void *items_get_or_default(void*,s32);
extern void choice_anim_set_amplitude(s32);
extern void choice_items_init_wave(void*,s32,s32,s32,s32);
extern void board_player_set_visual_state(void*,s32);
extern void sound_play_rotating_effect(s32);
extern s32 wave_items_step(void*,s32);
extern s32 blc_entry_has_anim_result(u8);
s32 board_four_piece_wave_tick(void) {
 State54360 *p=&board_four_piece_wave_state;
 u8 *info=board_get_turn_info();
 void *obj=items_get_or_default(board_player_table,info[2]);


 switch(p->state) {
 case 0:
 board_event_overlay_state[1]=1;p->choice=255;
 choice_anim_set_amplitude(10);choice_items_init_wave(p->rest,4,10,0,0);
 board_player_set_visual_state(obj,4);sound_play_rotating_effect(16);p->state++;break;
 case 1:if(wave_items_step(p->rest,0))p->state++;break;
 case 2:if(blc_entry_has_anim_result(board_get_turn_info()[2]))p->state++;break;
 case 3:if(D_0893C00C.query(&p->choice,8,0)){board_player_set_visual_state(obj,7);p->state++;}break;
 case 4:if(++p->timer>=60){p->timer=60;p->state++;}break;
 default:return 1;
 }return 0;
}