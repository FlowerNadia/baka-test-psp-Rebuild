typedef struct {u8 pad[0x14];f32 x,y;} Item;
extern u8 board_scene_state[],board_player_table[];
extern Item *items_get_or_default(void*,s32);
extern void board_player_set_cpu_control(Item*,s32);
extern void board_motion_set_pixel_xy(void*,s16,s16);
extern void board_load_group_table(void);
void board_init_camera_and_controls(void){
s32 selected=board_scene_state[0x46];
void *pos=board_scene_state+0xa8;
s16 x=(s32)items_get_or_default(board_player_table,selected)->x-176;
board_motion_set_pixel_xy(pos,x,(s16)((s32)items_get_or_default(board_player_table,board_scene_state[0x46])->y-6));
board_load_group_table();
{ s32 i;for(i=0;i<board_scene_state[0x44];i++){
if(i!=board_scene_state[0x45])board_player_set_cpu_control(items_get_or_default(board_player_table,i),1);
else board_player_set_cpu_control(items_get_or_default(board_player_table,i),0);
}}
}