typedef struct {s32 a,b,c,d,e; f32 f,g; s32 h,i,j;} Item;
typedef struct {u8 state,one; s16 timer; u8 age; s8 fade; u8 pad6[4]; s16 t; u8 padC[4]; u8 phase,tick,flag; u8 pad13[0x1D]; f32 speed; u8 pad34[4]; f32 scale; u8 pad3C[4]; f32 distance,start;} State;
typedef struct {u8 p0[0x19]; u8 selected; u8 p1A[0xA]; u8 index,flag; u8 p26[0x20]; u8 player; u8 p47[9]; s32 handle; u8 p54[0x28]; s32 handle7c; u8 p80[0x48]; s32 handlec8; State st; u8 p114[0x24]; struct {u8 p[16]; f32 angle;} *wheel;} Global;
extern Global board_scene_state;
extern u8 board_player_table[];
extern struct {void *p[4]; s32 (*input)(s32); s32 (*held)(s32);} pad_api;
extern struct {void *p[3]; f32 (*ease)(u8); void *q[14]; s32 (*step)(void*,s32,s32);} D_0893C00C;
extern f32 board_wheel_stop_angles[];
extern Item *items_get_or_default(void*,u8);
extern void sound_play_rotating_effect(s32),audio_stop_channel(s32),camera_setup_projection_and_view(s32),board_init_wheel_models(void),board_play_voice_unless_skipping(s32,u8),board_play_wheel_result_voice(s32,Item*,u8),memset(void*,s32,s32);
extern s32 audio_channel_is_idle(s32),board_finish_voice_if_ready(void),board_wheel_result_step(void),board_sidebar_step(s32,s32),board_info_panel_step_alpha(s32,s32);
extern u8 board_roll_wheel(u8),board_apply_wheel_multiplier(u8,u8);
static inline void tick_state(State *s,f32 amount){if(++s->tick>=(u8)(s32)((12.0f-amount*12.0f)+6.0f)){s->tick=0;sound_play_rotating_effect(7);}}
static inline s32 item_mode_is(s32 value,u8 expected){return value==expected;}
u8 update_wheel_selection_state(void) {
Global *g=&board_scene_state; State *s=&g->st; Item item;
s32 input=pad_api.input(0), held=pad_api.held(0); u8 ready=0;
f32 amount=D_0893C00C.ease(s->timer&255),angle,target; u8 duration; s32 step;
item=*items_get_or_default(board_player_table,g->player);
{s32 phase=s->phase+4;s->phase=phase; if((u8)phase>=128) s->phase=0;}
switch(s->state) {
case 0: board_play_voice_unless_skipping(5,((u8*)&item)[9]); camera_setup_projection_and_view(0); board_init_wheel_models(); s->one=1; s->flag=1; s->state=1; break;
case 1: if(D_0893C00C.step(&s->t,8,88))s->state=2; break;
case 2: sound_play_rotating_effect(7); s->state=3; break;
case 3:
step=D_0893C00C.step(&s->timer,4,64);
duration=(u8)(s32)((12.0f-amount*12.0f)+6.0f);
if(step)s->state=4;
if(++s->tick>=duration){s->tick=0;sound_play_rotating_effect(7);}
{f32 *p=&g->wheel->angle; angle=*p+amount*0.4f; *p=angle;
if(!(angle<6.2831855f))*p=angle-6.2831855f; else if(angle<0.0f)*p=angle+6.2831855f;}
break;
case 4:
tick_state(s,amount);
{f32 *p=&g->wheel->angle;angle=*p+amount*0.4f;*p=angle;
if(!(angle<6.2831855f))*p=angle-6.2831855f;else if(angle<0.0f)*p=angle+6.2831855f;}
{s32 fade=s->fade+8;s->fade=fade;if((s8)fade>=64)s->fade=64;}
if(item_mode_is(((u8*)&item)[8],1)){
if(held&512)ready=2;
else {if(++s->age>=90){s->age=90;ready=1;}if(audio_channel_is_idle(2))ready++;}
if(ready>=2){board_play_voice_unless_skipping(6,((u8*)&item)[9]);sound_play_rotating_effect(8);s->state=5;}
}else if(input&8192){board_play_voice_unless_skipping(6,((u8*)&item)[9]);sound_play_rotating_effect(8);s->state=5;}
else if(input&16384){sound_play_rotating_effect(1);s->one=0;s->state=10;}break;
case 5:
tick_state(s,amount);
{f32 *p=&g->wheel->angle;angle=*p+amount*0.4f;*p=angle;
if(!(angle<6.2831855f))*p=angle-6.2831855f;else if(angle<0.0f)*p=angle+6.2831855f;}
s->fade-=8;
if(s->fade<=0){s->fade=0;{u8 selected=board_roll_wheel(g->player);g->selected=selected;g->index=selected;}
s->distance=0.0f;angle=g->wheel->angle;target=board_wheel_stop_angles[g->selected-1];
if(angle<target)s->distance=target-angle;else if(angle>target)s->distance=6.2831855f-(angle-target);
s->distance+=6.2831855f;s->start=g->wheel->angle;
if(audio_channel_is_idle(2))goto selected; if(input&8192){selected:audio_stop_channel(2);s->state=6;}}
break;
case 6:
s->timer--;duration=(u8)(s32)((12.0f-amount*12.0f)+6.0f);
if(s->timer<=0||((input&8192)&&((u8*)&item)[8]==0)){s->timer=0;s->state=7;board_play_wheel_result_voice(g->handle,&item,g->index);s->speed=16.0f;}
if(++s->tick>=duration){s->tick=0;sound_play_rotating_effect(7);}
g->wheel->angle=s->distance*D_0893C00C.ease((64-s->timer)&255)+s->start;
angle=g->wheel->angle;if(!(angle<6.2831855f))g->wheel->angle=angle-6.2831855f;break;
case 7: if(board_finish_voice_if_ready()){audio_stop_channel(2);s->state=8;}break;
case 8: if(held&512){s->t=0;s->scale=1.0f;g->flag=1;((u8*)g)[0xDF]=1;s->state=9;}
else if(board_wheel_result_step()){((u8*)g)[0xDF]=1;s->state=9;}break;
case 9: {u8 selected=board_apply_wheel_multiplier(g->player,g->index);g->selected=selected;g->index=selected;}s->state=11;break;
case 10:
ready=board_sidebar_step(g->handlec8,1);ready+=D_0893C00C.step((u8*)g+0x16,16,255);
if((u8)(ready+board_info_panel_step_alpha(g->handle7c,1))>=3){((u8*)g)[0xDF]=2;s->state=11;}break;
default: ready=((u8*)g)[0xDF];memset(s,0,72);return ready;
}return 0;
}
