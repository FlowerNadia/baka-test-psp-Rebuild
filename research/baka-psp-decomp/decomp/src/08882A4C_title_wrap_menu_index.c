extern u8 title_scene_state[];
extern void options_move_voice_cursor(s32,s32),memset(void*,s32,s32),anim_counter_load_preset(void*,s32,s32),title_init_prompt_animation(void),title_init_menu_animation(void);
s32 spin_forever(void){for(;;){} options_move_voice_cursor(0,-1);return 0;}
void title_init_animation(s32 a){u8*p=title_scene_state; a&=255;memset(p+0x68,0,0x4c);anim_counter_load_preset(p+0x7c,14,1);p[0x6c]=0;p[0x6d]=0;if(a==1)title_init_prompt_animation();else title_init_menu_animation();}
u8 title_wrap_menu_index(u8 a,s8 b,u8 c){s8 r;if((s8)a+b<0)r=a+b+c;else if(a+b>=c)r=a+b-c;else r=a+b;return r;}
s32 title_blink_start_prompt(void){u8*p=title_scene_state;u8 n=++p[0x70];s16 v;if(n<32){if(((p[0x70]/8)&1)==0)*(s16*)(title_scene_state+0x5c)=0;else *(s16*)(title_scene_state+0x5c)=255;return 0;}*(s16*)(p+0x5c)=0;p[0x70]=0;return 1;}
