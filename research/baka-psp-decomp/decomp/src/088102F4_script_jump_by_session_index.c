typedef struct {s32 zero;u32 script;s32 x;u8 state,padD,flag;u8 p[0x1a5-15];s8 timer;u8 p1;u8 mode;} State27;
extern State27 dialogue_script_state;extern u8 scenario_session[];
u16 *script_lookup_text_with_hook(u16);void scenario_reset_shake(void);s32 msg_is_fast_forward(void);void choice_anim_set_amplitude(s32);s32 wave_items_step(void*,s32);
void script_jump_by_session_index(void){dialogue_script_state.state=1;dialogue_script_state.flag=0;{u32 p=dialogue_script_state.script+2;s32 index=scenario_session[0x2d]*2;dialogue_script_state.script=(u32)script_lookup_text_with_hook(((u16*)(p+index))[-1]);}}
u8 msg_wait_timer_tick(u8 a){if(a==0&&(dialogue_script_state.mode==1||dialogue_script_state.mode==2)){if(dialogue_script_state.timer>0){dialogue_script_state.timer--;if(msg_is_fast_forward())dialogue_script_state.timer-=2;if(dialogue_script_state.timer<0)dialogue_script_state.timer=0;return 0;}}scenario_reset_shake();return 1;}
typedef struct {u8 p[0x5c];s16 a,b;u8 rest[0xb0];} Item27;
#define BASE ((u8*)&dialogue_script_state)
#define SH(o) (*(s16*)(BASE+(o)))
#define SB(o) (*(s8*)(BASE+(o)))
s32 choice_fade_unselected(void){s32 n=0,i=0,count=SB(0xfc),selected;Item27*p;
if(i<count){selected=SH(0xf0);p=(Item27*)BASE;do{if(i!=selected){p->b-=16;if(p->b<0){p->a=0;p->b=0;n++;}}i++;p=(Item27*)((u8*)p+20);}while(i<count);}
if(n>=count-1){s32 t=SH(0xfe)+1;SH(0xfe)=t;if((s16)t>=31)return 1;}return 0;}
s32 choice_step_row_animation(void){u8*p,*q;s32 i,r,count;choice_anim_set_amplitude(0x88);p=BASE;r=wave_items_step(BASE+0x118,0);i=0;count=SB(0xfc);if(i<count){q=BASE;do{((Item27*)p)->b=((struct Src27 {u8 p[0x122];u16 v;}*)q)->v;q+=12;p+=20;i++;}while(i<count);}return r!=0;}