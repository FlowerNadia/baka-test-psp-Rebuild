typedef struct {u8 state,active;s16 value;} State;
extern State D_0895B9B8;
extern s32 (*D_0893C00C[])(s16*,s32,s32);
extern void screenshot_clear_state(void),screenshot_reset(void),system_menu_set_alpha(s32),system_menu_restore_scene_step(void),system_menu_reset_screenshot(void);
extern s32 screenshot_tick_wrapper(void),audio_transition_both_to_sentinel(s32);
s32 system_menu_screenshot_step(void) {
s32 r,waiting;
switch(D_0895B9B8.state){
case 0:
if(audio_transition_both_to_sentinel(0)){system_menu_set_alpha(0);screenshot_clear_state();D_0895B9B8.state++;D_0895B9B8.active=1;}
return 0;
case 1:
if(screenshot_tick_wrapper()){D_0895B9B8.state++;D_0895B9B8.active=0;}
return 0;
case 2:
system_menu_restore_scene_step();
r=D_0893C00C[18](&D_0895B9B8.value,32,255)+1;
system_menu_set_alpha(D_0895B9B8.value&65535);
waiting=r<2;
for(;waiting;){return 0;}
switch(waiting){case 0:done:screenshot_reset();system_menu_reset_screenshot();return 1;default:break;}
return 0;
default:system_menu_reset_screenshot();return 1;
}
}
