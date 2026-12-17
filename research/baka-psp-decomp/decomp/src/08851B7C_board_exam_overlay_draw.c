typedef struct {u8 state;u8 pad[3];s16 x,y;u8 widget[0x29c];u8 buffer[0x60];} Screen;extern Screen lap_bonus_screen;
extern void text_block_reset(void*);extern void text_block_init(void*,s32,s32,s32,s32,s32);extern void text_block_append_string(void*,s32,s32,s32,s32);extern void text_block_build_texture(void*);extern void *memset(void*,s32,s32);
void board_reset_lap_bonus_text(void){text_block_reset(lap_bonus_screen.widget);}
void board_build_lap_bonus_notice(void){void*p=lap_bonus_screen.widget;text_block_init(p,0,14,0,0,61);text_block_append_string(p,0,52,170,194);text_block_build_texture(p);}
void lap_bonus_screen_reset(void){lap_bonus_screen.state=0;lap_bonus_screen.x=0;lap_bonus_screen.y=0;memset(lap_bonus_screen.buffer,0,96);}
extern u8 board_exam_overlay_state[];extern void board_exam_banner_draw(void);extern void lap_bonus_screen_draw(void);
void board_exam_overlay_draw(void){if(board_exam_overlay_state[4])board_exam_banner_draw();if(board_exam_overlay_state[0])lap_bonus_screen_draw();}