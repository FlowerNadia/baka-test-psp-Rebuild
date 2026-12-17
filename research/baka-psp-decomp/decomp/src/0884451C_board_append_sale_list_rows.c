typedef struct {u8 p[0xd];s8 offset;u8 q[6];u8 ids[1];} List;
typedef struct {u8 p[0x134];s32 handle;} Draw;
extern List board_sale_menu_state;extern Draw board_scene_state;
extern s32 board_sale_visible_rows(void),board_tile_id(u8),board_tile_group(u8);
extern void text_block_append_string(s32,s32,u16,s32,s16);
void board_append_sale_list_rows(void){s16 row=0;s32 n=board_sale_visible_rows();s32 i;
for(i=0;i<n;i++){u8 id=board_sale_menu_state.ids[i+board_sale_menu_state.offset];s32 x=(board_tile_id(id)-10)&255;s32 y=board_tile_group(id);s32 handle=board_scene_state.handle;y+=20;s16 r=row+80;
text_block_append_string(handle,0,y&65535,34,r);
text_block_append_string(board_scene_state.handle,0,(x+10)&65535,118,r);
row+=22;}}