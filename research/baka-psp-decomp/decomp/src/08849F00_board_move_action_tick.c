typedef struct {s32 a;union {s32 word;struct {u8 a,id,c,d;}bytes;}b;s32 c;union {u32 word;u8 kind;}d;s32 e;f32 x,y;s32 f,g,h;} Info49;
typedef struct {u8 pad[0x16];u8 item[7];u8 state;u8 pad1e[7];u8 timer;u8 pad26[0x20];u8 id;u8 pad47[0x35];s32 h7c;u8 pad80[0x48];s32 hc8;u8 rest[0x74];} State49;
typedef struct {u8 pad[0x4c];s32(*fn)(void*,s32,s32);} Ops49;
extern State49 board_scene_state;
extern Ops49 D_0893C00C;
extern u8 board_player_table[];
extern Info49 *items_get_or_default(void*,u8);
extern s32 board_sidebar_step(s32,s32),board_info_panel_step_alpha(s32,s32);
extern void board_reset_wheel(void),board_landing_reset(u8),board_dialogue_teardown(void);
extern s32 board_wheel_and_move_tick(void),board_landing_tick(void),board_try_landing_reaction(u8),board_dialogue_tick(void);
u8 board_move_action_tick(void){
 Info49 info=*items_get_or_default(board_player_table,board_scene_state.id);
 u32 r; u8 n;struct {u8 val;} next;
 switch(board_scene_state.state){
 case 0:board_scene_state.state=1;break;
 case 1:
 n=board_sidebar_step(board_scene_state.hc8,0);
 n+=D_0893C00C.fn(board_scene_state.item,16,0);
 n+=board_info_panel_step_alpha(board_scene_state.h7c,0);
 if(n>=3){board_reset_wheel();board_scene_state.state=7;
 if(info.d.kind!=12){board_reset_wheel();board_scene_state.state=2;}}
 break;
 case 2:r=board_wheel_and_move_tick();if(r==1){board_landing_reset(info.b.bytes.id);board_scene_state.timer=0;board_scene_state.state=3;}else if(r==2){board_scene_state.state=0;return 2;}break;
 case 3:if(board_landing_tick())board_scene_state.state=4;break;
 case 4:{u8 id=info.b.bytes.id;next.val=6;r=board_try_landing_reaction(id); {u8 val=next.val;if(r)val=5;board_scene_state.state=val;}}break;
 case 5:if(board_dialogue_tick()){board_dialogue_teardown();board_scene_state.state=6;}break;
 default:board_scene_state.state=0;return 1;
 }
 return 0;
}