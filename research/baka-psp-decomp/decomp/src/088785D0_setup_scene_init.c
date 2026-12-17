typedef struct {u8 pad0[4];u8 mode;u8 pad5;u8 a,b,c;u8 pad9[0x2e];u8 count;u8 pad38[0xc];u8 ids[4];u8 pad48[0x678];} G8;
typedef struct {u8 pad[0xd9c];u8 selected[4];u8 rest[0x60];} H8;
typedef struct {u8 pad[0x48];s32(*getmode)(void);u8 rest[12];} F8;
extern G8 setup_scene_state;
extern H8 scenario_session;
extern F8 scene_api;
extern void memset(void*,s32,s32),sprite_dialog_set_visible_alpha(s32);
extern u8 party_count_valid(void*);
void setup_scene_init(void){
 s32 i;
 memset(&setup_scene_state,0,0x6c0);
 setup_scene_state.mode=scene_api.getmode()!=20;
 if(scene_api.getmode()==20)setup_scene_state.mode=0;
 else if(scene_api.getmode()==21)setup_scene_state.mode=1;
 else if(scene_api.getmode()==23){
 setup_scene_state.count=party_count_valid(scenario_session.selected);
 for(i=0;i<setup_scene_state.count;i++)setup_scene_state.ids[i]=scenario_session.selected[i];
 for(;i<4;i++)setup_scene_state.ids[i]=255;
 setup_scene_state.mode=2;
 }else setup_scene_state.mode=1;
 sprite_dialog_set_visible_alpha(0);
 setup_scene_state.b=0;setup_scene_state.a=0;setup_scene_state.c=0;
}