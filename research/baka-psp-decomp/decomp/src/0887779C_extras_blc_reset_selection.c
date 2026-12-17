extern u8 extras_menu_state[];
s32 blc_entry_reset_animation(u8); s32 blc_build_character_frame(u8,u8,s32); s32 anim_counter_load_preset(void*,s32,s32);
u16 extras_blc_grid_offset(u8,u8);
u16 extras_blc_grid_index(u8 a,u8 b){s32 t=extras_menu_state[0x424]*72; return t+extras_blc_grid_offset(a,b);}
void extras_blc_update_selection(s32 a){if(a&255)anim_counter_load_preset(extras_menu_state+0x3fc,8,0); *(u16*)(extras_menu_state+0x42a)=extras_blc_grid_index(extras_menu_state[0x422],extras_menu_state[0x423]);}
void extras_blc_reset_selection(void){u8 *p=extras_menu_state+0x3fc;blc_entry_reset_animation(p[0x26]);blc_build_character_frame(p[0x26],p[0x27],1);extras_menu_state[0x612]=0;extras_menu_state[0x613]=0;}
u32 *flip_vec3_sign_bits(u32*out,const u32*in){u32 x=in[0]^0x80000000,y=in[1]^0x80000000,z=in[2]^0x80000000;out[0]=x;out[1]=y;out[2]=z;return out;}