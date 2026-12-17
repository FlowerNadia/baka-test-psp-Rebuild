typedef struct {u8 bytes[0x438];} Obj7;
extern Obj7 board_turn_tile_scores;
typedef struct {u8 kind,pad,flag,pad2;s32 value;} S7;extern S7 board_event_overlay_state;
void board_tile_scores_clear(Obj7*);void board_player_reset(void*);
Obj7 *board_tile_scores_at(Obj7*p,s32 i){if(i<4)return &p[i];else return p;}
void board_tile_scores_reset_global(void){board_player_reset((u8*)&board_turn_tile_scores+0x410);board_tile_scores_clear(&board_turn_tile_scores);}
void board_tile_scores_clear_four(Obj7*p){s32 i;for(i=0;i<4;i++)board_tile_scores_clear(&p[i]);}
void board_event_overlay_clear(void);void board_bounce_overlay_reset(void);void board_exam_overlay_reset(void);void board_four_piece_wave_reset(void);void lap_bonus_screen_reset(void);void board_shake_overlay_reset(void);void board_warp_overlay_reset(u8);void board_tile_group_flash_reset(void);void board_group_gain_overlay_reset(void);void board_group_loss_overlay_reset(void);void board_cash_particles_reset(void);void board_random_direction_reset(void);
void board_event_overlay_begin(u8 a,u8 b,s32 c){board_event_overlay_clear();s32 kind=a;if(kind>=13)kind=0;board_event_overlay_state.kind=kind;board_bounce_overlay_reset();board_exam_overlay_reset();board_four_piece_wave_reset();lap_bonus_screen_reset();board_shake_overlay_reset();board_warp_overlay_reset((board_event_overlay_state.kind-5)&255);board_tile_group_flash_reset();board_group_gain_overlay_reset();board_group_loss_overlay_reset();board_cash_particles_reset();board_random_direction_reset();board_event_overlay_state.value=c;board_event_overlay_state.flag=b;}