typedef struct {u32 a[5];f32 x,y;u32 b[3];} Info40;
typedef struct {u8 state,active,alpha,pad,result,selected,pad2,timer;} Menu;
typedef struct {u32 pad[4];u32 (*input)(s32);} InputOps;
typedef struct {u32 pad[18];s32 (*up)(u8*,s32,s32);s32 (*down)(u8*,s32,s32);} FadeOps;
typedef struct {u8 pad[34];u8 flag;u8 pad2[133];u8 at168[1];} Sys;
extern InputOps pad_api;extern FadeOps D_0893C00C;extern Menu board_card_target_state;extern Sys board_scene_state;extern u8 board_player_table[];
extern Info40 *items_get_or_default(void*,u8);
extern void board_card_target_clear(void),board_build_card_player_prompt(void);extern u8 board_card_target_handle_input(void);extern s32 board_map_view_tick(s32);extern s32 board_motion_step(void*);extern void board_camera_pan_to(u16,s16,s16);
u8 board_card_target_tick(u8 *out){u32 keys=pad_api.input(0);Info40 info=*items_get_or_default(board_player_table,board_card_target_state.selected);s32 state=board_card_target_state.state,next,r;
switch(state){
case 0:board_card_target_state.active=1;board_build_card_player_prompt();board_camera_pan_to(30,(s16)(s32)info.x,(s16)(s32)info.y);board_card_target_state.state=1;break;
case 1:if(D_0893C00C.up(&board_card_target_state.alpha,16,255))board_card_target_state.state=2;break;
case 2:r=board_card_target_handle_input();if(r){board_card_target_state.result=r;*out=board_card_target_state.selected;board_card_target_state.state=4;}else if(keys&4096){board_card_target_state.active=0;board_scene_state.flag=1;board_card_target_state.state=3;}break;
case 3:if(board_map_view_tick(1)==2){board_scene_state.flag=0;board_card_target_state.state=4;}break;
case 4:if(board_motion_step(board_scene_state.at168))board_card_target_state.state=5;break;
case 5:if(D_0893C00C.down(&board_card_target_state.alpha,16,0))board_card_target_state.state=6;break;
default:{u8 result=board_card_target_state.result;board_card_target_clear();return result;}}

next=board_card_target_state.timer+4;board_card_target_state.timer=next;if((next&255)>=128)board_card_target_state.timer-=128;return 0;
}