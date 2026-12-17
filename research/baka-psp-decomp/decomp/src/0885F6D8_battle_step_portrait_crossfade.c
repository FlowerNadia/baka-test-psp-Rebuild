#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern s32 D_FFFFFF,board_reaction_state,D_0893C00C;
typedef struct {u8 p[0x21a];u16 a;u8 p1[6];u16 aa;u8 p2[0x32];u16 b;u8 p3[6];u16 bb;u8 p4[0x28];u16 x;u8 p5[3];u8 flag;} Popup;
extern Popup D_08B0FEF8;
extern s32 slot_draw_crossfade_at(s32,s32,s32,s32,s32),choice_anim_set_amplitude(s32),wave_items_step(void*,s32);
void scene_draw_slot_portrait(u8 n){s32 x,y;x=-40;if(n!=0){if(n==5){x=-40;goto inside;}}else{inside:if(n==0)x=264;y=64;if(n==0)y=-40;slot_draw_crossfade_at(n,x,y,0,0);}}
void scene_scale_color_alpha(s32*p,s32 c,s16 a){if(p){if(a!=255){*p=(((((u32)(c&0xff000000)>>24)*a)/255U&255)<<24)|(c&(s32)&D_FFFFFF);}else{*p=c;}}}
void board_reaction_step_entry_waves(void){s32 n;choice_anim_set_amplitude(0x128);n=(wave_items_step((u8*)&board_reaction_state+0x2c,0)!=0)&255;if(((n+(wave_items_step((u8*)&board_reaction_state+0x38,0)!=0))&255)>=2){F(&board_reaction_state,s8,0x26)=0;F(&board_reaction_state,s8,0x27)=0;F(&board_reaction_state,s8,0)=1;F(&board_reaction_state,s8,5)=0;}}
typedef s32(*Callback)(void*,s32,s32);
void battle_step_portrait_crossfade(void){if(D_08B0FEF8.flag==1 && F(&D_0893C00C,Callback,0x48)(&D_08B0FEF8.x,16,255)){if(D_08B0FEF8.a!=65535){D_08B0FEF8.aa=D_08B0FEF8.a;D_08B0FEF8.a=65535;}if(D_08B0FEF8.b!=65535){D_08B0FEF8.bb=D_08B0FEF8.b;D_08B0FEF8.b=65535;}D_08B0FEF8.x=0;D_08B0FEF8.flag=0;}}