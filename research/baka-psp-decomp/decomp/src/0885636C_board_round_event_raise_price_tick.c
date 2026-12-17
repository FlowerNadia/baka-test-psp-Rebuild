typedef struct {u8 pad[2];u8 id,p3,unit,p5,p6,state,delay,value;} Obj;
typedef struct {u8 pad[9];u8 value;} Rec;
extern char board_player_table[];
s32 board_tile_pixel_x(u8);s32 board_tile_pixel_y(u8);void board_camera_pan_to(s32,s32,s16);void board_set_focus_player(u8);
s32 select_first_byte_excluding(void*,u8);Rec*items_get_or_default(void*,s32);
s32 board_camera_pan_tick(void);void board_event_overlay_begin(s32,s32,s32);s32 board_event_overlay_tick(void);
s32 board_tile_price(u8);void board_adjust_tile_price(u8,s32);
s32 board_round_event_raise_price_tick(Obj*p){
s32 x;u8 id;
switch(p->state){
case 0:x=board_tile_pixel_x(p->unit);board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(p->unit)-100));
board_set_focus_player(p->id);
p->value=items_get_or_default(board_player_table,select_first_byte_excluding(board_player_table,p->id))->value;
p->state=1;break;
case 1:if(board_camera_pan_tick())p->state=2;break;
case 2:p->delay=0;p->state=3;break;
case 3:board_event_overlay_begin(8,0,0);p->state=4;break;
case 4:if(board_event_overlay_tick())p->state=5;break;
case 5:id=p->unit;board_adjust_tile_price(id,board_tile_price(id)*2);p->state=6;break;
default:p->state=0;return 1;
}
return 0;
}