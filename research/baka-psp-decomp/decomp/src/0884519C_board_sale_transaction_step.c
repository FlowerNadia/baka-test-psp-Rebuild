typedef struct {u8 state,active;s16 fade;u8 page;s8 offset;u8 action,flag,id;u8 rest[4419];} Sub;
typedef struct {s32 a,b;u8 type,pad[3];s32 c,d;f32 x,y;s32 e,f,g;} Item;
typedef struct {u8 pad0[0x16];s16 alpha;u8 pad18[10];u8 mode;u8 pad23[35];u8 selected;u8 rest[249];} Menu;
typedef struct {u8 pad0[2];s16 alpha;u8 pad4;u8 flag;u8 pad6[2];Sub sub;} State;
typedef struct {u8 pad[0x48];s32 (*fadein)(void*,s32,s32);s32 (*fadeout)(void*,s32,s32);} API;
extern API D_0893C00C;extern State board_sale_menu_state;extern Menu board_scene_state;extern u8 board_player_table[];
extern Item *items_get_or_default(void*,u8);extern void board_fill_sale_tiles(u8);extern void board_build_sale_list(void);
extern s32 board_tile_pixel_x(u8),board_tile_pixel_y(u8),board_tile_group(u8);extern void board_camera_pan_to(s32,s32,s16);
extern s32 board_camera_pan_tick(void);extern u8 board_poll_sale_input(void);extern void board_motion_snap_to_target(void*),board_reset_tile_picker(void*),board_update_sale_row_effects(void);
extern void board_tile_info_set_filter(void*,s32);extern s32 board_tile_picker_step(void*,s32,s32);extern void board_camera_pan_to_player(Item*);
extern void sound_play_rotating_effect(s32),board_event_overlay_begin(s32,s32,s32),board_sell_tile(u8),board_update_group_tile_bonus(s32);extern s32 board_event_overlay_tick(void);
s32 board_sale_transaction_step(void){
 State *st=&board_sale_menu_state;Sub *p=&st->sub;Menu *m=&board_scene_state;Item item=*items_get_or_default(board_player_table,m->selected);
 switch(p->state){
 case 0:p->id=m->selected;board_fill_sale_tiles(p->id);board_build_sale_list();p->active=1;p->state=1;if(item.type==1)p->flag=st->flag;break;
 case 1:if(D_0893C00C.fadein(&p->fade,16,255)){u8 id=(u8)(((u8*)st)[st->sub.page+st->sub.offset+0x14]&255);s32 x=board_tile_pixel_x(id);s32 y=board_tile_pixel_y(id);board_camera_pan_to(30,x,(s16)(y-100));p->state=2;}break;
 case 2:{u8 result;board_camera_pan_tick();result=board_poll_sale_input();if(result==1){board_motion_snap_to_target((u8*)m+0xA8);p->action=result;p->state=4;}else if(result==3){board_reset_tile_picker((u8*)m+0x114);m->mode=2;board_motion_snap_to_target((u8*)m+0xA8);p->active=0;p->state=3;}board_update_sale_row_effects();break;}
 case 3:board_tile_info_set_filter((u8*)m+0x11C,7);if(board_tile_picker_step((u8*)m+0x114,0,0)==2){board_build_sale_list();board_camera_pan_to_player(&item);m->mode=0;p->active=1;p->state=2;}break;
 case 4:{u8 r=D_0893C00C.fadeout(&p->fade,16,0);if((u8)(r+board_camera_pan_tick())>=2){sound_play_rotating_effect(30);board_event_overlay_begin(7,0,0);p->active=0;p->state=5;}if(p->action==2)m->alpha=255-(p->fade*st->alpha)/255;board_update_sale_row_effects();break;}
 case 5:if(board_event_overlay_tick()){u8 id=(u8)(((u8*)p)[st->sub.page+st->sub.offset+12]&255);board_sell_tile(id);board_update_group_tile_bonus(board_tile_group(id));p->state=6;}break;
 default:p->state=0;return 2;
 }return 0;
}