extern void dialogue_draw_grid(u8,s32,s16,s32,s32,u16);
void dialogue_draw_grid_at_x(u8 a,s32 b,s16 c,u16 d){dialogue_draw_grid(a,b,c,0,0,d);}
extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(s32,s32,s32),dialogue_draw_frame_parts(s32,s32,s32,s32,s32);
typedef struct {u8 p[0x60];s32 x;} G;extern G sprite_resource_table;
void dialogue_draw_window_frame(s32 a,s32 b,s32 c){render_set_vertex_depth(7);sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.x+12,1,1);dialogue_draw_frame_parts(0,0,0,5,c);}
typedef struct {u8 p[0x957];u8 flag;u8 q[2];s16 n;} H;extern H dialogue_script_state;
typedef struct {u8 p[3];u8 state;} I;extern I scenario_modes;
typedef struct {u8 p[0x48];s32(*cb)(void);} J;extern J scene_api;
extern void snapshot_menu_draw(void),scenario_draw_edge_sprites(s32,s32),system_menu_draw_overlay(void);
void scenario_draw_play_overlay(void){if(scene_api.cb()==3){switch(scenario_modes.state){case 3:snapshot_menu_draw();return;case 2:if(dialogue_script_state.flag==1)scenario_draw_edge_sprites(255-dialogue_script_state.n,12);system_menu_draw_overlay();break;}}}
void dialogue_draw_visible_grid(u8 a,s32 b,u16 c){s32 x;if(b&0xff000000){x=0;if(((u8*)&dialogue_script_state)[a+0x214])x=0x89;dialogue_draw_grid_at_x(a,b,x,c);}}