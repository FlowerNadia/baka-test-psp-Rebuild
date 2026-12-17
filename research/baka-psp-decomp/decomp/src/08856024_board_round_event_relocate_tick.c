typedef struct {u8 pad[9];u8 id;u8 pad2[10];float x,y;} Item56024;
typedef struct {u8 pad[2];u8 index;u8 pad3;u8 value;u8 pad5[2];u8 state,timer,old;} Work56024;
extern u8 board_player_table[];
extern Item56024 *items_get_or_default(void*,u8);
extern void board_camera_pan_to_player(Item56024*),board_set_focus_player(u8),board_camera_set_position(s16,s16),board_event_overlay_begin(s32,s32,s32),board_player_relocate(Item56024*,u8),board_players_snap_to_tiles(void*);
extern s32 board_camera_pan_tick(void),board_event_overlay_tick(void);
s32 board_round_event_relocate_tick(Work56024*p){Item56024*item=items_get_or_default(board_player_table,p->index);switch(p->state){
case 0:board_camera_pan_to_player(item);board_set_focus_player(p->index);p->old=item->id;p->state=1;break;
case 1:if(board_camera_pan_tick())p->state=2;break;
case 2:if(++p->timer>=30){p->timer=0;p->state=3;}break;
case 3:board_event_overlay_begin(5,0,0);p->state=4;break;
case 4:if(board_event_overlay_tick())p->state=5;break;
case 5:board_player_relocate(item,p->value);board_players_snap_to_tiles(board_player_table);board_camera_set_position((s16)((s32)item->x-176),(s16)((s32)item->y-6));p->state=6;break;
case 6:board_event_overlay_begin(6,0,0);p->state=7;break;
case 7:if(board_event_overlay_tick())p->state=8;break;
default:p->state=0;return 1;}return 0;}