typedef struct {u8 pad[0x16];s16 alpha;u8 pad2[0xE];u8 active,enabled;u8 pad3[7];u8 grey;} Draw652;
extern Draw652 board_scene_state;
extern u8 D_00FFFFFF[],D_00808080[];extern u32 sprite_resource_table[];
extern void sprite_set_active_resource(s32);
extern void sprite_draw_id_at(s32,s16,s16,s32,u32);
extern void texture_bind_with_offsets(u32,s32,s32);
extern void board_draw_framed_window(s16,s16,u32,s32);
extern void board_draw_options_rows(s16,s16,u32);
extern void sprite_dialog_draw(void);
void board_draw_options_window(s16 x,s16 y,u32 input){
u32 color;
s32 alpha=board_scene_state.alpha<<24;
color=alpha|(input&(u32)D_00FFFFFF);
if(board_scene_state.enabled && board_scene_state.alpha){
if(board_scene_state.grey) color=alpha|(u32)D_00808080;
sprite_set_active_resource(0x37);
texture_bind_with_offsets(sprite_resource_table[0x370/4]+12,0,0);
board_draw_framed_window(x,y,color,1);
sprite_draw_id_at(0x13,x+8,y+4,0xFFFF,color);
board_draw_options_rows(x,y,color);
if(board_scene_state.active)sprite_dialog_draw();
}
}