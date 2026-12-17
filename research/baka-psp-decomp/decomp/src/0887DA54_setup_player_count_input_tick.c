typedef struct {void *p[4];s32(*poll)(s32);} InputDA;
extern InputDA pad_api;
typedef struct {u8 state,p1[2],next,p4[3],choice,p8[20],active,index,left,right;} MenuDA;
extern MenuDA setup_scene_state;
void sound_play_rotating_effect(s32);
s32 setup_player_count_input_tick(void){
 s32 keys=pad_api.poll(0);
 if(!setup_scene_state.active){
  if(keys&0x2000){
   setup_scene_state.active++;
   setup_scene_state.choice=setup_scene_state.index;
   sound_play_rotating_effect(0);
 done:return 0;
  }
  else if(keys&0x4000){setup_scene_state.state=4;setup_scene_state.next=1;sound_play_rotating_effect(1);}
  else if(keys&0x80){
   if(setup_scene_state.index<=0)goto done;
   setup_scene_state.left=10;setup_scene_state.index--;sound_play_rotating_effect(2);
  }
  else if(keys&0x20){
   if(setup_scene_state.index>=2)goto done;
   setup_scene_state.right=10;setup_scene_state.index++;sound_play_rotating_effect(2);
  }
  else goto done;
  goto done;
 }
 setup_scene_state.active=0;return 1;
}
