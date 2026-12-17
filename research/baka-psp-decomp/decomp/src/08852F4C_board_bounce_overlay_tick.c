typedef struct {u8 x[2];s8 state;u8 alpha;s16 pos;s8 speed,bounce;u8 fade,timer;} Anim;
typedef struct {u8 pad[0x48];s32 (*up)(void*,s32,s32);s32 (*down)(void*,s32,s32);} AnimOps;
extern AnimOps D_0893C00C;
extern Anim board_bounce_overlay_state;
extern u8 board_scene_state[],board_player_table[],board_event_overlay_state[];
extern u8 *board_get_turn_info(void);
extern s32 items_get_or_default(void*,u8);
extern void board_player_set_visual_state(s32,s32),sound_play_rotating_effect(s32);
s32 board_bounce_overlay_tick(void){
 u8 *info=board_get_turn_info();
 s32 obj=items_get_or_default(board_player_table,info[2]);
 Anim *p=&board_bounce_overlay_state;
 s32 done=0;
 switch(p->state){
 case 0:board_event_overlay_state[1]=1;p->state=1;board_player_set_visual_state(obj,6);sound_play_rotating_effect(11);break;
 case 1:if(D_0893C00C.up(board_scene_state+0x3E,16,255))p->state=2;break;
 case 2:p->alpha+=2;if(p->alpha>=64){p->alpha=64;p->state=3;}break;
 case 3:
 p->speed++;
 p->pos+=p->speed;
 if(p->pos>=16){p->pos=16;p->speed=-p->speed>>1;if(p->bounce){p->bounce=0;p->state=4;}else p->bounce++;}
 break;
 case 4:
 if(D_0893C00C.up(p,8,255))done=1;
 p->fade+=4;
 if(p->fade>=128){p->fade=128;done=(u8)(done+1);}
 if(done>=2)p->state=5;
 break;
 case 5:p->timer++;if(p->timer>=120){board_event_overlay_state[1]=0;p->state=6;}break;
 case 6:if(D_0893C00C.down(board_scene_state+0x3E,16,0))p->state=7;break;
 default:return 1;
 }
 return 0;
}