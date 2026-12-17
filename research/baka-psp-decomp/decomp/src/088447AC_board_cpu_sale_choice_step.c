typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} Rec447;
extern u8 board_sale_menu_state[],board_scene_state[],board_player_table[];
extern Rec447 *items_get_or_default(void*,u8);
extern void board_sale_visible_rows(void);
extern void sound_play_rotating_effect(s32);
extern void board_move_sale_cursor(s32);
s32 board_cpu_sale_choice_step(void){
u8 *p=board_sale_menu_state+8;
Rec447 r=*items_get_or_default(board_player_table,board_scene_state[0x46]);
board_sale_visible_rows();
if(p[7]==p[p[4]+*((s8*)p+5)+12]){
if(++board_sale_menu_state[6]>=50){sound_play_rotating_effect(0);board_sale_menu_state[6]=0;return 1;}
}else{if(++board_sale_menu_state[6]>=20){board_sale_menu_state[6]=0;board_move_sale_cursor(1);}}
return 0;}