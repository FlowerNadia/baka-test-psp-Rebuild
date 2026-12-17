typedef struct {u8 pad[4];u8 pos;s8 delta;} Scroll;
typedef struct {u8 pad[4];u8 count;u8 pad5[3];Scroll scroll;u8 padE[6];u8 ids[4420];} Menu;
extern Menu board_sale_menu_state;
extern s32 board_sale_visible_rows(void),cursor_step_wrap(void*,s8,s32,s32),board_tile_pixel_x(u8),board_tile_pixel_y(u8);
extern void sound_play_rotating_effect(s32),board_build_sale_list(void),board_camera_pan_to(s32,s32,s16);
void board_move_sale_cursor(s8 dir){Menu *m=&board_sale_menu_state;Scroll *p=&m->scroll;s32 n=board_sale_visible_rows();s32 sum,x;u8 id;
if(cursor_step_wrap(&p->pos,dir,n,0)){
 if(n!=board_sale_menu_state.count){s32 pos=p->pos;s8 delta=p->delta;sum=pos+delta;if(dir>0){if(sum<board_sale_menu_state.count-1){p->delta=delta+dir;sound_play_rotating_effect(2);}}else if(sum>0){p->delta=delta+dir;sound_play_rotating_effect(2);}}
 board_build_sale_list();m=(Menu*)((m->scroll.pos+m->scroll.delta)+(u8*)m);
}else{sound_play_rotating_effect(2);m=(Menu*)((m->scroll.pos+m->scroll.delta)+(u8*)m);}
id=m->ids[0];x=board_tile_pixel_x(id);board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(id)-100));}