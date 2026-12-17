extern void dialogue_draw_grid_at_x(s32,s32,s32,s32);
typedef struct {u8 p[0x957];u8 flag;u8 q[2];s16 n;} H;extern H dialogue_script_state;
typedef struct {u8 p[3];u8 state;} I;extern I scenario_modes;
typedef struct {u8 p[0x48];s32(*cb)(void);} J;extern J scene_api;
extern void snapshot_menu_draw(void),scenario_draw_edge_sprites(s32,s32),system_menu_draw_overlay(void);
void scenario_draw_play_overlay(void){if(scene_api.cb()==3){if(scenario_modes.state==3){snapshot_menu_draw();return;}else if(scenario_modes.state==2){if(dialogue_script_state.flag==1)scenario_draw_edge_sprites(255-dialogue_script_state.n,12);system_menu_draw_overlay();}}}
void dialogue_draw_visible_grid(u8 a,s32 b,u16 c){s32 x;if(b&0xff000000){x=0;if(((u8*)&dialogue_script_state)[a+0x214])x=0x89;dialogue_draw_grid_at_x(a,b,x,c);}}