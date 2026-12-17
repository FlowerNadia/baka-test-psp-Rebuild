typedef struct { u8 pad[0xD4]; s32 x,y; u8 rest[0x1C]; u8 f8,f9,fa,fb; } Menu4;
extern Menu4 options_scene_state;
extern void sound_play_rotating_effect(s32);
void options_move_voice_cursor(s8 dx,s8 dy){
 options_scene_state.x+=dx;options_scene_state.y+=dy;
 if(dy>0 && (options_scene_state.y>=7 || (options_scene_state.x>0 && options_scene_state.y>=9))){
 if(options_scene_state.y>=11)options_scene_state.y=0;
 }else if((dx&options_scene_state.x)<0){ options_scene_state.x=0;return;
 }else if((dy&options_scene_state.y)<0){options_scene_state.y=10;
 }else if(dx>0 && options_scene_state.x>0){options_scene_state.x=0;return;}
 if(dy<0){
 options_scene_state.f8=1;options_scene_state.fa=1;options_scene_state.fb=0;options_scene_state.f9=0;
 }else if(dy>0){
 options_scene_state.f8=1;options_scene_state.fa=0;options_scene_state.fb=1;options_scene_state.f9=0;
 }
 sound_play_rotating_effect(2);
}