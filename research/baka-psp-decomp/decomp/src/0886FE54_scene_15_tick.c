typedef struct Rec {u8 p[20];u16 a,b;u8 q[316];} Rec;
typedef union State {Rec rec[4];struct {u8 p0[0x32];u8 value;u8 p33[0x14D];u16 id;u8 p182[0x3DE];u32 pressed,repeat,held;u8 p56C[0x6C];u8 step,mode,p5da[3],selected,p5de,flag,tick;u8 p5e1[3];u16 timerA,timerB;u8 p5e8[0x16];u16 timer,id2;u8 restore,skip,active,cursor,result;u8 p607[5];s8 direction;u8 p60d[0x2F];u8 anim[12];} f;} State;
typedef struct Global {u8 p[6];u16 id;u8 p8[4];u16 flag;u8 pe[0x3A];u8 sound;} Global;
typedef struct Input {u8 p[12];u32(*repeat)(s32);u32(*pressed)(s32);u32(*held)(s32);} Input;
typedef struct Callbacks {u8 p[0x14];void(*set)(s32);u8 p18[8];void(*reset)(void);u8 p24[0x28];s32(*query)(void);} Callbacks;
typedef struct Menu {u8 p[16];s32(*enter)(void);u8 p14[4];s32(*exit)(void);u8 p1c[4];} Menu;
extern State extras_menu_state;
extern Global game_runtime_flags;
extern Input pad_api;
extern Callbacks scene_api;
extern Menu extras_menu_callbacks[];
extern s32 extras_load_assets_tick(void),extras_carousel_ready_stub(void);
extern void extras_reset_carousel_animation(void),extras_dispatch_draw(void),extras_dispatch_submenu_input(void),extras_carousel_slide_tick(void);
extern void sound_play_rotating_effect(s32),audio_stop_channel(s32),voice_play_group_for_character(s32,s32),system_menu_set_selection(u8);
extern s8 extras_offset_index(u8,s32,s32);
extern s32 audio_channel0_transition_step_default(u16,s32,s32);
extern void toggle_state_init(void*,s32,s32,s32,s32);
static inline u8 is_mode3(void){s32 value=scene_api.query();switch(value){case 3:return 1;default:return 0;}}
void scene_15_tick(void) {
 s32 step; s32 yes;u8 next;s32 i;Rec *r;
 extras_menu_state.f.pressed=pad_api.pressed(0);
 extras_menu_state.f.repeat=pad_api.repeat(0);
 extras_menu_state.f.held=pad_api.held(0);
 step=extras_menu_state.f.step; switch(step) {
 case 0:
 if(!extras_load_assets_tick())return;
 extras_menu_state.f.step=1;extras_menu_state.f.mode=5;extras_menu_state.f.tick=0;
 game_runtime_flags.flag=0;scene_api.reset();
 extras_menu_state.f.mode=6;
 if(extras_menu_state.f.restore==1)extras_menu_state.f.id=extras_menu_state.f.id2;
 extras_menu_state.f.restore=0;game_runtime_flags.flag=0;scene_api.reset();
 yes=is_mode3();
 if(yes)extras_menu_state.f.mode=extras_menu_state.f.selected;
 extras_reset_carousel_animation();
 extras_menu_state.f.timerB=0;extras_menu_state.f.timerA=0;
 yes=is_mode3();
 if(yes)system_menu_set_selection(game_runtime_flags.sound);
 return;
 case 1:
 if(audio_channel0_transition_step_default(extras_menu_state.f.id2,2,255)){
 if(extras_menu_state.f.skip==1){extras_menu_state.f.step=2;extras_menu_state.f.skip=0;}
 else {next=2;yes=is_mode3();if(yes)next=4;extras_menu_state.f.step=next;}
 }break;
 case 2:if(extras_carousel_ready_stub()){extras_menu_state.f.timer=255;extras_menu_state.f.step++;}break;
 case 3:
 if(extras_menu_state.f.active){extras_carousel_slide_tick();break;}
 if(extras_menu_state.f.pressed&0x2000){
 for(i=0;i<4;i++){extras_menu_state.rec[i].b=0;extras_menu_state.rec[i].a=0;}
 extras_menu_state.f.step=step+1;sound_play_rotating_effect(0);
 if(extras_menu_state.f.selected==0){if(extras_menu_state.f.value>=100)voice_play_group_for_character(102,255);else voice_play_group_for_character(101,255);}
 else if(extras_menu_state.f.selected==1)voice_play_group_for_character(104,255);
 else if(extras_menu_state.f.selected==3)voice_play_group_for_character(103,255);
 else if(extras_menu_state.f.selected==2)voice_play_group_for_character(100,255);
 }else if(extras_menu_state.f.pressed&0x4000){extras_menu_state.f.step=7;sound_play_rotating_effect(1);audio_stop_channel(2);}
 else if(extras_menu_state.f.repeat&0x80){
 extras_menu_state.f.active=1;extras_menu_state.f.cursor=0;extras_menu_state.f.direction=-1;
 extras_menu_state.f.result=extras_offset_index(extras_menu_state.f.selected,2,4);
 toggle_state_init(extras_menu_state.f.anim,120,16,1,1);sound_play_rotating_effect(2);
 }else if(extras_menu_state.f.repeat&0x20){
 extras_menu_state.f.active=1;extras_menu_state.f.cursor=0;extras_menu_state.f.direction=1;
 extras_menu_state.f.result=extras_offset_index(extras_menu_state.f.selected,-2,4);
 toggle_state_init(extras_menu_state.f.anim,120,16,1,1);sound_play_rotating_effect(2);
 }break;
 case 4:if(extras_menu_callbacks[extras_menu_state.f.selected].enter()){extras_menu_state.f.mode=extras_menu_state.f.selected;extras_menu_state.f.step++;}break;
 case 5:if(extras_menu_callbacks[extras_menu_state.f.selected].exit()){extras_menu_state.f.flag=0;extras_menu_state.rec[extras_menu_state.f.selected].b=255;extras_menu_state.f.step++;}break;
 case 6:extras_dispatch_submenu_input();break;
 case 7:if(audio_channel0_transition_step_default(65535,1,255)){extras_menu_state.f.step++;extras_menu_state.f.mode=5;}break;
 default:if(game_runtime_flags.flag==2)scenario_start_with_record(15,game_runtime_flags.id,0);
 else{scene_api.set(2);game_runtime_flags.flag=0;}return;
 }
 extras_dispatch_draw();
}