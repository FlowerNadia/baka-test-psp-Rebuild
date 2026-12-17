typedef struct{u8 prefix[8]; s16 x,y,w,h;u8 active,timer;s16 alpha;u8 phase,pad[3];} Particle;
typedef struct{u8 state,active,pad[2],count,pad2[3];u8 data[384];} Effect;
typedef struct{u8 pad[1],active,pad2[2];s32 value;} Settings;
typedef struct{void*pad[5];void(*seed)(s32);s32(*range)(s32);void*pad2[13];s32(*time)(void);} RandomAPI;
extern Effect board_cash_particle_state;extern Settings board_event_overlay_state;extern RandomAPI D_0893C00C;extern u8 board_player_table[];
extern s32 board_get_focus_player(void),blc_entry_has_anim_result(s32),board_cash_particles_step(void),items_get_or_default(void*,s32);extern void board_cash_particles_reset(void),sound_play_rotating_effect(s32),board_player_set_visual_state(s32,s32);
s32 board_cash_loss_overlay_tick(void){s32 state=board_cash_particle_state.state,i,phase,info;Particle*p;s32 c2,w,h,alpha;s32 (*rng)(s32);s32 x;switch(state){case 0:
board_event_overlay_state.active=1;board_cash_particle_state.active=1;board_cash_particle_state.count=board_event_overlay_state.value/30+6;if(board_cash_particle_state.count>=24)board_cash_particle_state.count=24;else if(board_cash_particle_state.count<6)board_cash_particle_state.count=6;
i=0;if(i<board_cash_particle_state.count){c2=2;w=232;h=54;alpha=255;p=(Particle*)&board_cash_particle_state;phase=0;do{D_0893C00C.seed(D_0893C00C.time());x=c2-(u16)D_0893C00C.range(5);rng=D_0893C00C.range;p->x=x;p->y=-((u16)rng(6)+8);p->w=w;rng=D_0893C00C.range;p->h=h;p->timer=rng(40)+30;p->phase=phase;p->active=1;p->alpha=alpha;i++;p=(Particle*)((u8*)p+16);phase+=2;}while(i<board_cash_particle_state.count);}
board_cash_particle_state.state=1;sound_play_rotating_effect(30);info=board_get_focus_player();board_player_set_visual_state(items_get_or_default(board_player_table,info),4);break;
case 1:if(board_cash_particles_step())board_cash_particle_state.state=2;break;
case 2:if(blc_entry_has_anim_result(board_get_focus_player())){info=board_get_focus_player();board_player_set_visual_state(items_get_or_default(board_player_table,info),0);board_cash_particle_state.state=3;}break;
default:board_event_overlay_state.active=0;board_cash_particles_reset();return 1;}return 0;}