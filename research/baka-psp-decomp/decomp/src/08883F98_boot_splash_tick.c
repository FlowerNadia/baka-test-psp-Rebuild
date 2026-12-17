extern s32 texture_upload_selected_group4_step(void),audio_wait_poll(void);
extern void texture_select_group4(s32,s32,s32,s32),texture_draw_selected_group4(s32),audio_wait_configure(s32,s32,s32);
extern s32 (*fade_api[])(s32);
extern u32 boot_splash_state;
s32 boot_splash_tick(void){
 u32 state=boot_splash_state;
 switch(state){
 case 0:state=1;texture_select_group4(104,1,65536,4096);boot_splash_state=state;return 0;
 case 1:if(texture_upload_selected_group4_step())boot_splash_state=2;return 0;
 case 2:if(fade_api[8](8)){audio_wait_configure(0x6008,0,120);boot_splash_state=3;}break;
 case 3:if(audio_wait_poll())boot_splash_state=4;break;
 case 4:if(fade_api[9](8))boot_splash_state=5;break;
 default:boot_splash_state=0;return 1;
 }texture_draw_selected_group4(-1);return 0;
}