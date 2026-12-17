extern u8 text_grid_state[];
extern void text_wrap_grid_cursor(u8,u8),text_capture_next_row(void);
void dialogue_grid_newline(void){text_grid_state[0]=text_grid_state[17];text_grid_state[1]++;text_wrap_grid_cursor(text_grid_state[2],text_grid_state[3]);text_capture_next_row();}
typedef s32 (*UICallback)(void*,s32,s32);
extern u8 D_0893C00C[],sprite_dialog_state[];
#define F(p,o,t) (*(t*)((u8*)(p)+(o)))
s32 sprite_dialog_fade_out(void){s32 r; s16 v;r=F(D_0893C00C,0x4c,UICallback)(sprite_dialog_state+0x58,15,0);if(sprite_dialog_state[0x5f]==0)v=(F(sprite_dialog_state,0x58,s16)<<6)/255;else if(sprite_dialog_state[0x5f]==1)v=(F(sprite_dialog_state,0x58,s16)<<7)/255;else v=0;F(sprite_dialog_state,0x5a,s16)=v;if(r)return 1;return 0;}
extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern s32 sprite_get_x_advance(s32);
void sprite_dialog_draw_piece(s32 id,s16*x,s16 y,s32 a){s32 n=id&65535;if(n<83){sprite_draw_id_at(n,*x,y,65535,a);*x+=sprite_get_x_advance(n);}}
void sprite_dialog_draw_pieces_16_36_37(s16 x,s16 y,s32 a){s16 orig=x;sprite_dialog_draw_piece(16,&x,y,a);sprite_dialog_draw_piece(36,&x,y,a);x=orig;sprite_dialog_draw_piece(37,&x,(s16)(y+16),a);}