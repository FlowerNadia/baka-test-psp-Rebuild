extern struct {s16 p,a,p2,b;u8 pad[11];u8 active;} board_intro_state;
extern struct {u8 pad[0x4A0];u8 *p;} sprite_resource_table;
extern struct {u8 pad[0x2e];u8 mode;} scenario_session;
extern u8 D_00740188[],D_00740198[],D_00FFFFFF[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_resized_uv_at(s32,void*,s32,s32,s32,s32,s32),sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32),board_intro_draw_title_pieces(s32,s32,s16),board_draw_intro_counters(s32,s32,s32);
void board_intro_draw_rules_panel(void){
 u16 a; s32 color;
 if(board_intro_state.active){
 a=board_intro_state.a;
 color=(a<<24)|(s32)D_00FFFFFF;
 sprite_set_active_resource(0x4A);
 texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
 if(scenario_session.mode)sprite_draw_resized_uv_at(0x113,D_00740188,0x1E0,0x2A,0,0x72,color);
 else sprite_draw_resized_uv_at(0x113,D_00740198,0x1E0,0x2A,0,0x72,color);
 sprite_draw_horizontal_strip_at(0x141,0x5C,0x74,0xDC,0xFFFF,color);
 if(!scenario_session.mode)board_intro_draw_title_pieces(0xA4,0x7C,a);else board_intro_draw_title_pieces(0xA6,0x7C,a);
 sprite_set_active_resource(0x4A);
 texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
 board_draw_intro_counters(0xA6,0xA8,((a*board_intro_state.b/255)<<24)|(s32)D_00FFFFFF);
 }
}