#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern s32 D_FFFFFF,D_08B0FEF8,D_0893C00C;
typedef struct {u8 state,pad[4],flag,more[0x20],a,b,tail[0x30];} UIState;
extern UIState board_reaction_state;
extern s32 slot_draw_crossfade_at(s32,s32,s32,s32,s32),choice_anim_set_amplitude(s32),wave_items_step(void*,s32);
void scene_draw_slot_portrait(u8 n){s32 x,y;x=-40;if(n!=0){if(n==5){x=-40;goto inside;}}else{inside:if(n==0)x=264;y=64;if(n==0)y=-40;slot_draw_crossfade_at(n,x,y,0,0);}}
void scene_scale_color_alpha(s32*p,s32 c,s16 a){if(p){if(a!=255){*p=(((((u32)(c&0xff000000)>>24)*a)/255U&255)<<24)|(c&(s32)&D_FFFFFF);}else{*p=c;}}}
void board_reaction_step_entry_waves(void){s32 n;choice_anim_set_amplitude(0x128);n=(wave_items_step((u8*)&board_reaction_state+0x2c,0)!=0)&255;if(((n+(wave_items_step((u8*)&board_reaction_state+0x38,0)!=0))&255)>=2){board_reaction_state.a=0;board_reaction_state.b=0;board_reaction_state.flag=0;board_reaction_state.state=1;}}
typedef s32(*Callback)(void*,s32,s32);
void battle_step_portrait_crossfade(void){u16 a,b;u32 invalid=65535;if(F(&D_08B0FEF8,u8,0x28d)==1 && F(&D_0893C00C,Callback,0x48)((u8*)&D_08B0FEF8+0x288,16,255)){a=F(&D_08B0FEF8,u16,0x21a);b=F(&D_08B0FEF8,u16,0x256);if(a!=invalid){F(&D_08B0FEF8,u16,0x222)=a;F(&D_08B0FEF8,u16,0x21a)=65535;}if(b!=invalid){F(&D_08B0FEF8,u16,0x25e)=b;F(&D_08B0FEF8,u16,0x256)=65535;}F(&D_08B0FEF8,s16,0x288)=0;F(&D_08B0FEF8,u8,0x28d)=0;}}