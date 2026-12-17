typedef struct {s32 value;u8 p4,id,p6,p7,p8,voice;} I487;
typedef struct {u8 state,ready,choice,pad[9];s32 start,end;} T487;
typedef struct {u8 p0[0x22];u8 mode;u8 p23[0x23];u8 id;u8 p47[0x35];void* object;u8 p80[8];T487 task;u8 p9c[0x78];u8 dialog[8];u8 text[8];} G487;
extern G487 board_scene_state;extern u8 board_player_table[];
I487*items_get_or_default(void*,u8);s32 board_tile_price(u8);s32 board_player_sum_tile_levels(I487*);s32 board_tile_level_total(u8);s32 board_can_afford_tile(u8,u8);
void board_play_voice_unless_skipping(s32,u8);void board_build_equipment_acquire_prompt(void);s32 board_finish_voice_if_ready(void);s32 board_equipment_choice_tick(void);
void board_info_panel_set_visible(void*,s32);void sound_play_rotating_effect(s32);void board_event_overlay_begin(s32,s32,s32);
void board_reset_tile_picker(void*);void board_tile_info_set_filter(void*,s32);s32 board_tile_picker_step(void*,s32,s32);s32 board_event_overlay_tick(void);void board_player_set_cash(I487*,s32);void memset(void*,s32,s32);
void board_set_tile_owner(u8,u8);
s32 board_equipment_acquire_tick(void){
u8 id=board_scene_state.id;T487*t=&board_scene_state.task;I487*a=items_get_or_default(board_player_table,id);s32 n,k;
switch(t->state){
case 0:n=a->value;t->start=n-board_tile_price(a->id);n=board_player_sum_tile_levels(a);t->end=n+board_tile_level_total(a->id);
if(board_can_afford_tile(a->id,board_scene_state.id)){board_play_voice_unless_skipping(31,a->voice);board_build_equipment_acquire_prompt();t->ready=1;t->state=1;}else t->state=6;break;
case 1:if(board_finish_voice_if_ready())t->state=2;break;
case 2:if(board_equipment_choice_tick()){
if(t->choice==0){board_play_voice_unless_skipping(32,a->voice);board_info_panel_set_visible(board_scene_state.object,0);sound_play_rotating_effect(29);board_event_overlay_begin(7,0,0);t->state=4;}
else if(t->choice==1){t->state=6;}
else if(t->choice==240){board_reset_tile_picker(board_scene_state.dialog);board_scene_state.mode=2;t->state=3;}t->ready=0;}break;
case 3:board_tile_info_set_filter(board_scene_state.text,7);if(board_tile_picker_step(board_scene_state.dialog,0,0)){board_scene_state.mode=0;t->choice=0;board_build_equipment_acquire_prompt();t->ready=1;t->state=2;}break;
case 4:if(board_event_overlay_tick()){board_info_panel_set_visible(board_scene_state.object,1);board_set_tile_owner(a->id,board_scene_state.id);n=a->value;k=n-board_tile_price(a->id);board_player_set_cash(a,k);t->state=5;}break;
case 5:if(board_finish_voice_if_ready())t->state=6;break;
default:memset(t,0,20);board_info_panel_set_visible(board_scene_state.object,1);return 1;
}return 0;
}
void board_set_tile_owner(u8,u8);
