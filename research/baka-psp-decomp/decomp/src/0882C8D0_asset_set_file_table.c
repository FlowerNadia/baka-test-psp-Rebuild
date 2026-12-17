extern s32 asset_load_queue_is_empty(void);
extern s32 display_state[12],asset_file_state[6];
s32 game_is_asset_queue_empty(void){return asset_load_queue_is_empty()!=0;}
s32 display_has_extra_vblank(void){return display_state[11]!=0;}
void asset_set_file_table(s32 a,s32 b){asset_file_state[0]=a;a=(s32)asset_file_state;*(s32*)(a+4)=b;}
void display_set_extra_vblank(s32 a){display_state[11]=a&255;}
