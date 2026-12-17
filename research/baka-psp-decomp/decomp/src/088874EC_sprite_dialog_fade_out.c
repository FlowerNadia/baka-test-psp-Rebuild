extern u8 text_grid_state[];
extern void text_wrap_grid_cursor(u8,u8),text_capture_next_row(void);
void dialogue_grid_newline(void){text_grid_state[0]=text_grid_state[17];text_grid_state[1]++;text_wrap_grid_cursor(text_grid_state[2],text_grid_state[3]);text_capture_next_row();}
typedef s32(*UICallback)(void*,s32,s32,void*);
extern s32 D_0893C00C,sprite_dialog_state;
#define F(p,o,t) (*(t*)((u8*)(p)+(o)))
s32 sprite_dialog_fade_out(void){s32 r,v,t;UICallback cb=F(&D_0893C00C,0x4c,UICallback);r=cb((u8*)&sprite_dialog_state+0x58,15,0,(void*)cb);
if(F(&sprite_dialog_state,0x5f,u8)==0){t=((F(&sprite_dialog_state,0x58,s16)<<6)/255)<<16;goto conv;}v=0;if(F(&sprite_dialog_state,0x5f,u8)==1){t=((F(&sprite_dialog_state,0x58,s16)<<7)/255)<<16;conv:v=t>>16;}
F(&sprite_dialog_state,0x5a,s16)=v;if(r != 0){return 1;}return 0;}
extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern s32 sprite_get_x_advance(s32);
void sprite_dialog_draw_piece(s32 id,s16*x,s32 y,s32 a){s32 n=id&65535;if(n<83){sprite_draw_id_at(n,*x,(s16)y,65535,a);*x+=sprite_get_x_advance(n);}}
void sprite_dialog_draw_pieces_16_36_37(s16 x,s16 y,s32 a){s16 orig=x;sprite_dialog_draw_piece(16,&x,y,a);sprite_dialog_draw_piece(36,&x,y,a);x=orig;sprite_dialog_draw_piece(37,&x,(s16)(y+16),a);}