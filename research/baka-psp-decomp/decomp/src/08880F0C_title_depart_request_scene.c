extern u8 title_scene_state[],game_runtime_flags[];
typedef struct {void (*f[22])(s32);} API;
extern API scene_api;
extern void game_set_next_scene(s32,s32,s32,s32),scenario_reset_session(s32),save_playtime_start(s32),title_reset_draw_mode(s32);
void title_depart_request_scene(void){
game_runtime_flags[0x16]=title_scene_state[0xB7];
switch(title_scene_state[0xB7]){
case 0:save_playtime_start(1);scenario_reset_session(0);game_reset_scenario_and_font();scene_api.f[16](2);scene_api.f[5](5);break;
case 1:save_playtime_start(0);scenario_reset_session(0);game_reset_scenario_and_font();scene_api.f[16](2);scene_api.f[5](17);break;
case 3:game_runtime_flags[0x45]=0;game_set_next_scene(0,65535,65535,65535);scene_api.f[16](2);scene_api.f[5](7);break;
case 4:scene_api.f[16](15);scene_api.f[5](9);break;
case 5:scene_api.f[16](2);scene_api.f[5](13);break;
case 2:scene_api.f[5](21);break;
default:title_reset_draw_mode(2);title_scene_state[0xB4]=4;if(title_scene_state[0xB7]>=6)title_scene_state[0xB7]=0;break;
}

}
