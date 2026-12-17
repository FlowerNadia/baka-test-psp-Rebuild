typedef struct {u8 state,active,result,pad[9];s32 delta,value;} State;
typedef struct {u8 pad[0x22];u8 mode;u8 p23[0x23];u8 id;u8 p47[0x41];State state;u8 p9c[0x78];u8 dialog[8];u8 menu[0x24];} Global;
typedef struct {s32 value;u8 pad;u8 id;u8 p6[3];u8 flag;} Item;
extern Global board_scene_state;extern u8 board_player_table[];
extern Item *items_get_or_default(void*,u8);
extern void board_build_price_raise_prompt(void);extern s32 board_price_raise_choice_tick(void);extern s32 board_finish_voice_if_ready(void);extern s32 board_event_overlay_tick(void);extern s32 board_can_afford_price_raise(void);
extern s32 board_tile_price(u8);extern s32 board_tile_level_total(u8);extern void board_adjust_tile_price(u8,s32);extern void board_play_voice_unless_skipping(s32,u8);
extern void board_event_overlay_begin(s32,s32,s32);extern void board_reset_tile_picker(void*);extern void board_tile_info_set_filter(void*,s32);extern s32 board_tile_picker_step(void*,s32,void*);extern void board_player_set_cash(Item*,s32);extern void memset(void*,s32,u32);
s32 board_price_raise_tick(void) {
 u8 scratch[2];u8 selection=board_scene_state.id;State *s=&board_scene_state.state;Item *p=items_get_or_default(board_player_table,selection);u8 pid=p->id;s32 state=s->state;
 switch(state) {
 case 0:
 scratch[1]=pid;board_build_price_raise_prompt();
 {s32 value=p->value;s->delta=value-board_tile_price(scratch[1]);}
 s->value=board_tile_level_total(scratch[1]);
 board_play_voice_unless_skipping(0x25,p->flag);
 if(board_can_afford_price_raise()) {s->active=1;s->state=1;}else s->state=4;
 break;
 case 1:
 if(board_price_raise_choice_tick()) {
 if(s->result==0) {s->state=3;board_event_overlay_begin(8,0,0);}
 else if(s->result==1) s->state=4;
 else if(s->result==0xf0) {board_reset_tile_picker(board_scene_state.dialog);board_scene_state.mode=2;s->state=2;}
 s->active=0;
 }break;
 case 2:
 board_tile_info_set_filter(board_scene_state.menu,7);
 if(board_tile_picker_step(board_scene_state.dialog,0,scratch)) {board_build_price_raise_prompt();board_scene_state.mode=0;s->state=1;s->result=0;s->active=1;}break;
 case 3:
 if(board_event_overlay_tick()) {
 s->state=4;
 {s32 value=p->value;board_player_set_cash(p,value-board_tile_price(p->id));}
 {u8 id2=p->id;board_adjust_tile_price(id2,board_tile_price(id2));}
 }break;
 default:
 if(board_finish_voice_if_ready()) {memset(s,0,20);return 1;}break;
 }
 return 0;
}