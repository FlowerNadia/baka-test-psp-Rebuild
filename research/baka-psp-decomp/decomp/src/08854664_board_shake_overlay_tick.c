typedef struct {u8 phase,count,timer,pad;float fade;s16 x,y;} Shake;
extern Shake board_shake_overlay_state;
extern u8 board_player_table[],board_event_overlay_state[];
typedef struct {u8 b[10];} Actor;
extern Actor*board_get_turn_info(void),*items_get_or_default(void*,u8);
void board_player_set_visual_state(void*,s32);void sound_play_rotating_effect(s32);void voice_play_group_for_character(s32,u8);
typedef struct {void*p[6];s32(*range)(s32);} API8;
extern API8 D_0893C00C;
s32 board_shake_overlay_tick(void){
Shake*s=&board_shake_overlay_state;
Actor*info=board_get_turn_info();Actor*p=items_get_or_default(board_player_table,info->b[2]);
switch(s->phase){
case 0:

s->fade=1.0f;board_event_overlay_state[1]=1;board_player_set_visual_state(p,0);sound_play_rotating_effect(24);voice_play_group_for_character(81,items_get_or_default(board_player_table,board_get_turn_info()->b[1])->b[9]);s->phase=1;goto done;
case 1:s->fade-=0.05f;if(s->fade<=0.0f){s->fade=0.0f;s->phase=2;}goto done;
case 2:s->x=(u16)D_0893C00C.range(10)-5;s->y=(u16)D_0893C00C.range(10)-5;s->count++;s->phase=3;goto done;
case 3:if(s->count>=10){s->x=0;s->y=0;s->phase=4;}else s->phase=2;goto done;
case 4:{s32 t=s->timer+1;s->timer=t;if((u8)t>=120)s->phase=5;}goto done;
default:return 1;
}done:return 0;
}