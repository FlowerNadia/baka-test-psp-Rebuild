typedef struct {s32 a,b;u8 mode;u8 pad[11];f32 x,y;s32 c,d,e;} Rec448;
extern u8 board_scene_state[],board_player_table[];
extern s32 (*pad_api[])(s32);
extern Rec448 *items_get_or_default(void*,u8);
extern void board_sale_visible_rows(void),board_move_sale_cursor(s32),sound_play_rotating_effect(s32);
extern s32 board_cpu_sale_choice_step(void);
s32 board_poll_sale_input(void){
 Rec448 r=*items_get_or_default(board_player_table,board_scene_state[0x46]);
 s32 a=pad_api[4](0),b=pad_api[3](0),result=2;
 board_sale_visible_rows();
 if(r.mode==1)result=board_cpu_sale_choice_step();
 else if(b&64)board_move_sale_cursor(1);
 else if(b&16)board_move_sale_cursor(-1);
 else if(a&0x2000){sound_play_rotating_effect(0);result=1;}
 else if(a&0x4000){sound_play_rotating_effect(1);result=2;}
 else if(a&0x1000){sound_play_rotating_effect(0);result=3;}
 return result;
}