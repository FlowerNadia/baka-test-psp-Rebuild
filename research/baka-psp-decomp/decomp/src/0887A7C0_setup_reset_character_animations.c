extern u8 setup_scene_state[];
extern void character_frame_state_reset(u8);extern void blc_entry_reset_animation(u16);extern void blc_build_character_frame(u8,u8,s32);
void setup_reset_character_sprite_frame(u8 n){if(n<9)character_frame_state_reset(n);}
void setup_reset_character_animations(void){s32 i;u8*p;i=0;p=setup_scene_state;do{character_frame_state_reset(i);p[0x69c]=0;blc_entry_reset_animation(i);i++;p+=4;}while(i<9);}
void setup_set_character_animation(u8 n,u8 v){if(n<9 && v<8){setup_scene_state[n*4+0x69c]=v;blc_entry_reset_animation(n);}}
void setup_step_character_animation(u8 n){if(n<9)blc_build_character_frame(n,*(volatile s8*)(setup_scene_state+n*4+0x69c),1);}