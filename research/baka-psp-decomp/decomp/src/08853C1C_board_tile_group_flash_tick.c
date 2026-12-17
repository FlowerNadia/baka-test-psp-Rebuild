typedef struct{u8 state,active,p2[2],a,b;s16 alpha;u16 timer;u8 count,pB;struct{s16 x,y;} pos[8];} Fx;
typedef struct{u8 p0,active,id,p3;s32 all;} FxTarget;
extern Fx board_tile_group_flash_state;extern FxTarget board_event_overlay_state;
extern void (*scene_api[])(void);
extern void sound_play_rotating_effect(s32),group7_anim_configure(s32,s32,s32,s32),board_tile_group_flash_reset(void);
extern s32 group7_anim_play_step(s32),board_tile_count(void),board_tile_pixel_x(u8),board_tile_pixel_y(u8),board_tile_group(u8);
s32 board_tile_group_flash_tick(void){s32 i;switch((s32)board_tile_group_flash_state.state){
case 0:
board_event_overlay_state.active=1;board_tile_group_flash_state.active=1;
group7_anim_configure(5,8192,0,0);board_tile_group_flash_state.state=1;scene_api[9]();sound_play_rotating_effect(31);
if(board_event_overlay_state.all){for(i=0;i<board_tile_count();i++){u8 id=i;if(board_tile_group(id)==board_event_overlay_state.id){board_tile_group_flash_state.pos[board_tile_group_flash_state.count].x=board_tile_pixel_x(id)-176;board_tile_group_flash_state.pos[board_tile_group_flash_state.count].y=board_tile_pixel_y(id)-6;board_tile_group_flash_state.count++;}}}
else{board_tile_group_flash_state.pos[board_tile_group_flash_state.count].x=board_tile_pixel_x(board_event_overlay_state.id)-176;board_tile_group_flash_state.pos[board_tile_group_flash_state.count].y=board_tile_pixel_y(board_event_overlay_state.id)-6;board_tile_group_flash_state.count++;}break;
case 1:if(group7_anim_play_step(0)){scene_api[8]();board_tile_group_flash_state.state=2;}break;
case 2:board_tile_group_flash_state.a+=8;if(board_tile_group_flash_state.a>=64){board_tile_group_flash_state.a=64;board_tile_group_flash_state.state=3;}break;
case 3:if(++board_tile_group_flash_state.timer>=30){board_tile_group_flash_state.timer=0;board_tile_group_flash_state.state=4;}break;
case 4:board_tile_group_flash_state.alpha+=8;if(board_tile_group_flash_state.alpha>=128){board_tile_group_flash_state.alpha=128;board_tile_group_flash_state.state=5;}break;
case 5:board_tile_group_flash_state.b+=8;if(board_tile_group_flash_state.b>=64){board_tile_group_flash_state.b=64;board_tile_group_flash_state.state=6;}break;
default:board_event_overlay_state.active=0;board_tile_group_flash_reset();return 1;}return 0;}