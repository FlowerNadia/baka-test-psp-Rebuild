typedef struct EntryCF {u16 a,b;}EntryCF;
extern EntryCF scenario_sector_table[];
extern s32 asset_read_and_check_step(s32,s32,u16,s32);
s32 scenario_load_member_step(s32 a,s32 b){s32 i=b&65535;if(i<85)return asset_read_and_check_step(1,a,scenario_sector_table[i].b,i);return 0;}
extern struct {u8 pad[7];u8 index;u16 x;u16 id;} asset_load_state;
extern char asset_group4_descriptors[];
extern s32 texture_load_group4_step(u16,void*,s32,void*);
s32 texture_load_selected_group4_step(s32 a){if(texture_load_group4_step(asset_load_state.id,asset_group4_descriptors+asset_load_state.index*48,a,asset_group4_descriptors))return 1;return 0;}
extern s32 sceUtilityMsgDialogGetStatus(void),sceUtilityMsgDialogUpdate(s32),sceUtilityMsgDialogShutdownStart(void),sceUtilityMsgDialogInitStart(void*);
extern s32 psp_msg_dialog_update_result;
extern struct {u8 pad[0x24];void(*cb)(s32,void(*)(void));} game_runtime_api;
extern char psp_msg_dialog_params[];
void psp_msg_dialog_update_callback(void){u32 st=sceUtilityMsgDialogGetStatus();switch(st){case 1:return;
case 2:psp_msg_dialog_update_result=sceUtilityMsgDialogUpdate(1);return;
case 3:psp_msg_dialog_update_result=sceUtilityMsgDialogShutdownStart();case 4:return;
case 0:game_runtime_api.cb(0,0);psp_msg_dialog_update_result=0;break;default:return;
}}
s32 psp_msg_dialog_start(void){if(!sceUtilityMsgDialogInitStart(psp_msg_dialog_params)){game_runtime_api.cb(0,psp_msg_dialog_update_callback);return 1;}return 0;}