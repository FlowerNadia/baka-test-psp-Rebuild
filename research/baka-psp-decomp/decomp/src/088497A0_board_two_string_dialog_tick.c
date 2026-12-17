typedef union {struct {u16 x,y,w,h;};u16 a[4];} Rect7;
typedef struct {u8 p[0x2d];u8 phase,active;u8 pad[0x101];s32 handle;} State7;
extern State7 board_scene_state;
extern void text_block_init(s32,u8,s32,s32,s32,s32);
extern void text_block_append_group(s32,s32,void*,s32,s32);
extern void text_block_build_texture(s32);
extern void text_block_set_centered(s32,u8);
extern void text_block_set_dialog_mode(s32,u8);
extern s32 text_block_dialog_tick(s32);
s32 board_two_string_dialog_tick(u8 id,u8 a,u8 b,u16 x,u16 y){
Rect7 r;r.a[0]=0;r.a[1]=0;r.a[2]=65535;r.a[3]=65535;r.x=x;r.y=y;
switch((s32)board_scene_state.phase){
case 0:text_block_init(board_scene_state.handle,id,18,0,0,61);text_block_append_group(board_scene_state.handle,0,&r,0,0);text_block_build_texture(board_scene_state.handle);text_block_set_centered(board_scene_state.handle,a);text_block_set_dialog_mode(board_scene_state.handle,b);board_scene_state.active=1;board_scene_state.phase++;
default:return 0;
case 1:{s32 v=text_block_dialog_tick(board_scene_state.handle);if(v){board_scene_state.active=0;board_scene_state.phase=0;return v;}return 0;}
}}