typedef struct {u8 pad0[7];u8 state;u8 pad8;u8 timer;s16 alpha;u8 flagC;u8 padD[5];u8 flag12;u8 pad13;u8 anim[28];f32 velocity,y,scale,angle;} AnimState;
typedef struct {u8 pad[0xCC];AnimState anim;} SceneState;
extern SceneState board_scene_state;
extern void board_motion_set_target(void*,s32,s32,s32),board_motion_snap_to_target(void*),board_motion_compute_velocity(void*);
extern s32 board_motion_step(void*);
s32 board_wheel_result_step(void){
AnimState *p=&board_scene_state.anim;s32 state=p->state;s32 result=1;
switch(state){
case 0:p->scale+=0.1f;if(!(p->scale<1.0f)){p->scale=1.0f;p->state=state+1;}break;
case 1:p->angle+=0.4f;if(!(p->angle<6.2831855f))p->angle-=6.2831855f;else if(p->angle<0.0f)p->angle+=6.2831855f;
p->velocity-=1.0f;p->y-=p->velocity;
if(p->velocity<0.0f&&!(p->y< -56.0f)){p->angle=0.0f;p->y=-56.0f;p->scale=1.5f;p->state=state+1;}break;
case 2:if(++p->timer>=40){p->timer=0;p->state=state+1;}break;
case 3:p->alpha-=8;if(p->alpha<=0){p->flag12=0;p->alpha=0;board_motion_set_target(p->anim,14,240,136);board_motion_snap_to_target(p->anim);board_motion_set_target(p->anim,14,78,29);board_motion_compute_velocity(p->anim);p->flagC=1;p->state=4;}break;
case 4:p->scale-=0.035714287f;if(p->scale<=1.0f)p->scale=1.0f;if(board_motion_step(p->anim)){p->scale=1.0f;p->state++;}break;
default:((u8*)&board_scene_state)[0x25]=result;p->state=0;return result;
}return 0;
}