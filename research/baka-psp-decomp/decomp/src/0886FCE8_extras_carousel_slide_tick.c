typedef struct StateFCE8 {u8 pad0[0x5dd];u8 current,previous;u8 pad1[0x25];u8 active,state,pad606,flag;s16 x,y;s8 direction;u8 progress;u8 pad60e[6];f32 scale1,scale2;u8 pad61c[0x20];s32 tween0;s16 tweenValue,pad642;u16 tweenProgress,pad646;} StateFCE8;
extern StateFCE8 extras_menu_state;
extern s32 ui_step_slide_tween(void*);
extern void cursor_step_wrap(void*,s8,s32,s32);
void extras_carousel_slide_tick(void){
 s32 done,state; u8 *cur; s32 x,y;f32 t;
 switch(state=extras_menu_state.state){
 case 0:
 extras_menu_state.previous=extras_menu_state.current;
 cur=&extras_menu_state.current;
 state=1;
 cursor_step_wrap(cur,extras_menu_state.direction,4,1);
 extras_menu_state.flag=state;extras_menu_state.progress=0;
 x=-120;if(extras_menu_state.direction>0)x=120;extras_menu_state.x=x;
 y=544;if(extras_menu_state.direction>0)y=-176;extras_menu_state.y=y;
 extras_menu_state.scale1=1.f;extras_menu_state.scale2=.78f;extras_menu_state.state=state;break;
 case 1:
 done=ui_step_slide_tween(&extras_menu_state.tween0);
 extras_menu_state.progress=extras_menu_state.tweenProgress;
 if(extras_menu_state.direction>0)x=extras_menu_state.tweenValue;else x=-extras_menu_state.tweenValue;
 extras_menu_state.x=x;
 t=((f32)extras_menu_state.tweenValue/120.f)*.22000003f;
 extras_menu_state.scale1=t+.78f;extras_menu_state.scale2=1.f-t;
 if(done){extras_menu_state.flag=0;extras_menu_state.progress=0;extras_menu_state.x=0;extras_menu_state.scale1=.78f;extras_menu_state.scale2=1.f;extras_menu_state.state=2;}
 break;
 default:extras_menu_state.active=0;extras_menu_state.state=0;break;
 }
}