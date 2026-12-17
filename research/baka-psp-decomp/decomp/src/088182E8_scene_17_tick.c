typedef struct{u8 p[12];u8 state,sub;u8 pE[31];u8 id,flag,index;} MenuState;
typedef struct{u8 p[0x69];u8 ready,choice,result;} MenuResult;
extern MenuState scenario_session;extern MenuResult game_runtime_flags;extern u8 system_save_live[];
extern void (*scene_api[])(s32);
extern s32 (*fade_api[])(s32);
void scene17_start_scenario(s32);s32 system_flags_all_nine_set(void);s32 script_test_global_flag(s32);void voice_play_group_for_character(s32,u8);
void session_clear_match_setup(void);void session_load_match_preset(u8);s32 scene17_get_intro_id(u8);s32 scene17_get_finale_id(u8);s32 scene17_get_pre_match_id(u8,u8);s32 scene17_get_post_match_id(u8,u8);u8 character_mark_clear_and_find_unlock(u8);
void board_reset_scene(void);void sprite_dialog_open(u8,s32,s32,s32);s32 sprite_dialog_poll(void);void sprite_dialog_draw(void);void media_playback_init(s32,s32,s32,s32);
void scene_17_tick(void){
s32 flags=0,state,r;u8 next,id;
session_clear_match_setup();state=scenario_session.state;
switch(state){
case 0:scenario_session.id=255;if(script_test_global_flag(0)){sprite_dialog_open(39,0,255,2);scenario_session.state=1;}else{scene17_start_scenario(0);scenario_session.state=3;}break;
case 1:if(fade_api[8](8)){r=sprite_dialog_poll();if(r==1){game_runtime_flags.choice=1;scenario_session.state=2;}else if(r==2){game_runtime_flags.choice=0;scenario_session.state=2;}}sprite_dialog_draw();break;
case 2:if(fade_api[9](8)){if(game_runtime_flags.choice){scenario_session.state=3;}else{scene17_start_scenario(0);scenario_session.state=3;}}sprite_dialog_draw();break;
case 3:scenario_session.state=4;scene_api[16](17);scene_api[5](20);break;
case 4:scenario_session.state=5;scene17_start_scenario(scene17_get_intro_id(scenario_session.id));break;
case 5:case 8:case 11:scene17_start_scenario(scene17_get_pre_match_id(scenario_session.id,scenario_session.index));scenario_session.state++;break;
case 6:case 9:case 12:game_runtime_flags.ready=0;session_load_match_preset((state-6)/3);scenario_session.flag=0;board_reset_scene();scenario_session.state++;scene_api[16](17);scene_api[5](19);break;
case 7:case 10:case 13:if(!game_runtime_flags.ready){scenario_session.state=state-1;scene_api[16](17);scene_api[5](24);}else{game_runtime_flags.ready=0;scene17_start_scenario(scene17_get_post_match_id(scenario_session.id,scenario_session.index));scenario_session.state++;if(scenario_session.state!=14)scenario_session.index++;}break;
case 14:scene17_start_scenario(scene17_get_finale_id(scenario_session.id));scenario_session.sub=0;scenario_session.state=15;break;
case 15:switch((s32)scenario_session.sub){
case 0:if(system_save_live[0x15F1])flags=0x2008;id=character_mark_clear_and_find_unlock(scenario_session.id);if(id!=255){system_save_live[0x15E4+id]=1;game_runtime_flags.result=id;}media_playback_init(1,flags,1,0);scenario_session.sub=1;break;
case 1:scenario_session.sub=0;system_save_live[0x15F1]=1;next=16;if(!system_flags_all_nine_set()){if(game_runtime_flags.result!=255)next=17;else next=19;}scenario_session.state=next;break;
}break;
case 16:scenario_session.id=255;scene17_start_scenario(73);scenario_session.state=19;break;
case 17:sprite_dialog_open(game_runtime_flags.result+40,0,255,2);voice_play_group_for_character(106,game_runtime_flags.result);scenario_session.state=18;break;
case 18:if(fade_api[8](8)&&sprite_dialog_poll()==1){game_runtime_flags.result=255;scenario_session.state=19;}sprite_dialog_draw();break;
case 19:scene_api[16](0);scene_api[5](8);break;
}}