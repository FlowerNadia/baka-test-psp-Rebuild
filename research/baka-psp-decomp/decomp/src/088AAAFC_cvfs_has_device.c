/* identical to game_is_asset_queue_empty (matched), with its names changed by decompdecomp */
extern s32 cvfs_find_device(void);
extern s32 display_state[12],asset_file_state[6];
s32 cvfs_has_device(void){return cvfs_find_device()!=0;}
s32 display_has_extra_vblank(void){return display_state[11]!=0;}
void asset_set_file_table(s32 a,s32 b){asset_file_state[0]=a;asset_file_state[1]=b;}
void display_set_extra_vblank(s32 a){display_state[11]=a&255;}