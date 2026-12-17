typedef struct {u8 mode,phase;u8 pad[2];u8 flag;u8 rest[1723];} ScreenState;
extern ScreenState setup_scene_state;
typedef struct {u8 pad[0x640];u8 *first;u8 pad644[12];u8 *second;} MenuScreens;
extern MenuScreens sprite_resource_table;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void render_set_vertex_depth(s32);
extern void texture_draw_strip_480_tinted(s32);
extern void sprite_draw_id_at(u16,s32,s32,s32,s32);
extern void setup_draw_turn_order_panel(void);extern void setup_draw_end_condition_panel(void);extern void setup_draw_stage_panel(void);extern void setup_draw_character_panel(void);extern void setup_draw_player_count_panel(void);extern void sprite_dialog_draw(void);
void setup_draw(void){if(setup_scene_state.mode>=2 && setup_scene_state.mode<5){sprite_set_active_resource(0x64);texture_bind_with_offsets(sprite_resource_table.first+12,1,1);render_set_vertex_depth(2);texture_draw_strip_480_tinted(-1);sprite_set_active_resource(0x65);texture_bind_with_offsets(sprite_resource_table.second+12,1,1);render_set_vertex_depth(5);sprite_draw_id_at((u16)(setup_scene_state.flag!=1),2,2,0xffff,-1);setup_draw_turn_order_panel();setup_draw_end_condition_panel();setup_draw_stage_panel();setup_draw_character_panel();setup_draw_player_count_panel();if(setup_scene_state.phase>=11)sprite_dialog_draw();}}