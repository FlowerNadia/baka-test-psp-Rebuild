typedef struct {u8 pad[31];u8 selected;} G651;extern G651 board_scene_state;
extern u8 D_600082[];
void sprite_draw_tile_at(s32,void*,s16,s16,s32,s32);
void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
void board_draw_row_cursor(s16,s16,s32,s32,s32,u8,s32);
void board_draw_options_rows(s16 x,s16 y,s32 arg){
u8 *text=D_600082;s32 i; s32 xx;
board_draw_row_cursor((s16)(x-4),(s16)(y+20),64,80,16,board_scene_state.selected,arg);
i=0;xx=(x+6)&65535;
do{
u8 selected=board_scene_state.selected;
s32 yy=(y+20)&65535;
if(i==selected)sprite_draw_horizontal_strip_at(88,xx,yy,56,65535,arg);
else sprite_draw_horizontal_strip_at(91,xx,yy,56,65535,arg);
sprite_draw_tile_at(8,text,(s16)(x+8),(s16)(y+22),65535,arg);
y+=16;i++;text+=0xc0000;
}while(i<6);
}