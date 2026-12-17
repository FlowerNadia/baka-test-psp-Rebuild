typedef struct {u8 state,active;u16 alpha;u8 result;s8 value;u8 mode;} Item5;
typedef struct {s32 a,b,c,d,e;f32 x,y;s32 f,g,h;} Info5;
typedef struct {u8 pad[0x40];f32 scale;u8 pad44[2];u8 id;u8 pad47[0x61];u8 motion[1];} Global5;
extern Global5 board_scene_state;
extern u8 board_player_table[];
extern struct {u8 pad[0x48];s32 (*fadein)(void*,s32,s32);s32 (*fadeout)(void*,s32,s32);} D_0893C00C;
extern Info5 *items_get_or_default(void*,u8);
extern s32 board_poll_tile_picker(Item5*),board_motion_step(void*);
extern void board_motion_set_target(void*,s32,s16,s16),board_motion_compute_velocity(void*);
u8 board_tile_picker_step(Item5 *p,s32 arg,s8 *out){
 Info5 info;s32 mode=arg&255;s32 result;s16 x,y;
 info=*items_get_or_default(board_player_table,board_scene_state.id);
 switch(p->state){
 case 0:p->mode=mode;p->active=1;p->state=1;break;
 case 1:if(D_0893C00C.fadein(&p->alpha,16,255))p->state=2;break;
 case 2:result=board_poll_tile_picker(p);if(result){p->result=result;p->state=3;}break;
 case 3:if(D_0893C00C.fadeout(&p->alpha,16,0)){
 if(p->result==2 && mode==0){
 x=(s32)info.x-176;y=(s32)info.y-6;
 board_motion_set_target(board_scene_state.motion,30,(s16)(s32)(x*board_scene_state.scale),(s16)(s32)(y*board_scene_state.scale));
 board_motion_compute_velocity(board_scene_state.motion);p->state=4;
 }else p->state=5;
 }break;
 case 4:if(board_motion_step(board_scene_state.motion))p->state=5;break;
 default:if(out)*out=p->value;return p->result;
 }
 return 0;
}