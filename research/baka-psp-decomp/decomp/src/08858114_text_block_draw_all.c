extern u8 board_card_records[],board_player_table[],board_scene_state[];
extern s32 board_card_target_tick(u8*);
extern s32 items_get_or_default(void*,u8);
extern void board_player_set_timed_effect(s32,u8,u8),text_draw_block(u8*,u8,s16,s16,s32),board_tile_info_set_filter(void*,u8),board_tile_picker_step(void*,s32,void*);
void*board_get_card_record(u8 i){if(i>=34)i=0;return i*8+board_card_records;}
s32 card_use_target_timed_effect_tick(u8*a,u8 b,u8 c){s32 r=board_card_target_tick(a+3);if(r!=1){if(r==2)return 2;return 0;}board_player_set_timed_effect(items_get_or_default(board_player_table,a[3]),b,c);return 1;}
void text_block_draw_all(u8*a,s16 x,s16 y,s32 c){s32 i;for(i=0;i<a[3];i++)text_draw_block(a,i,x,y,c);}
void card_use_pick_tile_step(u8*a,u8 b){board_tile_info_set_filter(board_scene_state+0x11c,b);board_tile_picker_step(board_scene_state+0x114,1,a+10);}