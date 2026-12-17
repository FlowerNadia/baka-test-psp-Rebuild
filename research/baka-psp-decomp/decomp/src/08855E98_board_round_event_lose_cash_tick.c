typedef struct {u8 p[2];u8 id;u8 p2[4];u8 state,timer,old;u8 p3[2];s32 amount;u8 p4[677];u8 saved;} State;
typedef struct {s32 value;u8 pad[5];u8 kind;u8 p2[18];u8 mode;} Item;
extern u8 board_player_table[];
Item*items_get_or_default(void*,u8);void board_camera_pan_to_player(Item*);void board_set_focus_player(u8);s32 board_camera_pan_tick(void);void board_event_overlay_begin(s32,s32,s32);s32 board_event_overlay_tick(void);void board_player_set_cash(Item*,s32);u8 board_get_focus_player(void);void board_player_set_visual_state(Item*,u8);
s32 board_round_event_lose_cash_tick(State*p){Item*q=items_get_or_default(board_player_table,p->id);
switch(p->state){
case 0:board_camera_pan_to_player(q);board_set_focus_player(p->id);p->old=q->kind;p->saved=items_get_or_default(board_player_table,p->id)->mode;p->state=1;
done:return 0;
case 1:if(board_camera_pan_tick())p->state=2;goto done;
case 2:{s32 n=p->timer+1;p->timer=n;if((u8)n>=30){p->timer=0;p->state=3;}goto done;}
case 3:board_event_overlay_begin(11,0,p->amount);p->state=4;goto done;
case 4:if(board_event_overlay_tick())p->state=5;goto done;
case 5:board_player_set_cash(q,q->value-p->amount);p->state=6;goto done;
default:break;
}
board_player_set_visual_state(items_get_or_default(board_player_table,board_get_focus_player()),p->saved);p->state=0;return 1;
}