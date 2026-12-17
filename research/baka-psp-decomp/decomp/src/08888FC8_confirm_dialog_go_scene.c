typedef struct {u8 pad[0x5e];u8 category,p5f,index;} ActionState;
typedef struct {u16 action;u8 pad[6];} ActionEntry;
typedef struct {u8 pad[28];ActionEntry entries[8];} ActionTable;
typedef struct {s32 pad[5];void(*set)(s32);s32 pad18[12];s32(*get)(void);} ActionOps;
typedef struct {s32 pad[9];s32(*test)(s32);} CheckOps;
typedef struct {u8 pad[14];u8 value;} ValueState;
typedef struct {u8 pad[21];u8 flag;} FlagState;
extern ActionState system_menu_work;extern ActionTable system_menu_layouts[];
extern ActionOps scene_api;extern CheckOps fade_api;
extern ValueState scenario_session;extern FlagState game_runtime_flags;
extern s32 audio_transition_both_to_sentinel(s32);extern void system_menu_reset_screenshot(void),game_set_next_scene(s32,s32,s32,s32),system_menu_change_scene(s32,s32,s32);
s32 confirm_dialog_go_scene(s32 a,s32 b){
s32 first=a&65535,second=b&65535; s32 cat=system_menu_work.category;s32 action;
ActionTable*t=&system_menu_layouts[cat];
if(cat>=2)return 5;
action=t->entries[system_menu_work.index].action;
switch(action){
case 0:if(audio_transition_both_to_sentinel(1)){scenario_session.value=scene_api.get();system_menu_change_scene(4,first,second);return 0;}goto failed;
case 1:if(audio_transition_both_to_sentinel(1)){system_menu_change_scene(5,first,second);return 1;}goto failed;
case 2:if(fade_api.test(8)){system_menu_change_scene(7,first,second);return 2;}goto failed;
case 4:if(audio_transition_both_to_sentinel(1)){ActionOps*ops=&scene_api;scenario_session.value=ops->get();FlagState*f=&game_runtime_flags;void(*set)(s32)=ops->set;f->flag=0;set(0);return 4;}goto failed;
case 5:if(audio_transition_both_to_sentinel(1)){scene_api.set(15);return 4;}goto failed;
case 3:system_menu_reset_screenshot();game_set_next_scene(first,second,65535,65535);return 3;
default:return 255;
}
failed:return 255;
}