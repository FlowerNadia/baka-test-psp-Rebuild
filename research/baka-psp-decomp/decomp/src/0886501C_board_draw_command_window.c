typedef struct {u8 pad[0x16];s16 alpha;u8 pad2[15];u8 grey1;u8 pad3;u8 icon;u8 pad4[5];u8 grey2;} Draw650;
extern Draw650 board_scene_state;
extern u8 D_00FFFFFF[],D_00808080[];extern u32 sprite_resource_table[];
void sprite_set_active_resource(s32);
void sprite_draw_id_at(s32,s16,s16,s32,u32);
void texture_bind_with_offsets(u32,s32,s32);
void board_draw_framed_window(s16,s16,u32,s32);
void board_draw_row_cursor(s16,s16,s32,s32,s32,u8,u32);
void board_draw_command_rows(s16,s16,u32);
void board_draw_command_window(s16 x,s16 y,u32 input){
 s16 offset;u32 color;s32 alpha=board_scene_state.alpha;
 if(alpha){
 u32 shifted=alpha<<24;
 color=input&(u32)D_00FFFFFF;
 color=shifted|color;
 offset=((255-alpha)*30)/255;
 if(board_scene_state.grey2 || board_scene_state.grey1)color=shifted|(u32)D_00808080;
 sprite_set_active_resource(0x37);texture_bind_with_offsets(sprite_resource_table[0x370/4]+12,0,0);
 s32 raw=x-offset;
 x=(s16)raw;
 board_draw_framed_window(x,y,color,0);
 sprite_draw_id_at(12,raw+8,y+4,65535,color);
 board_draw_row_cursor(raw-4,y+20,64,80,16,board_scene_state.icon,color);
 board_draw_command_rows(x,y,color);
 }
}
