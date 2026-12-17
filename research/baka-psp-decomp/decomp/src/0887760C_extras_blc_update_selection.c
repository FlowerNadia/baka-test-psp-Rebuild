typedef struct {u8 pad[0x422];u8 a,b,c;u8 pad2[5];u16 result;} MenuState27;
extern MenuState27 extras_menu_state;
s32 anim_counter_load_preset(void*,s32,s32);u16 extras_blc_grid_index(u8,u8);
void extras_blc_update_selection(s32 a){if(a&255)anim_counter_load_preset((u8*)&extras_menu_state+0x3fc,8,0);extras_menu_state.result=extras_blc_grid_index(extras_menu_state.a,extras_menu_state.b);}