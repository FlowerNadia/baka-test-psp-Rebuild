extern void sprite_draw_tile_at(s32,void*,s16,s16,s32,s32);
extern s32 board_checkpoint_count(void);
extern s32 board_player_get_checkpoint(void*,u8);
extern void *items_get_or_default(void*,u8);
extern u8 board_player_table[], D_1401C0[];
void board_sidebar_draw_checkpoints(s32 unused,u8 id,s16 x,s16 y,s32 z){
s16 xpos=x;s32 i=0;void *base=board_player_table;u8 *p=D_1401C0;
for(;i<board_checkpoint_count();i++,p+=8){if(board_player_get_checkpoint(items_get_or_default(base,id),(u8)i)){sprite_draw_tile_at(0x22,p,xpos,y,65535,z);}xpos+=8;}
}