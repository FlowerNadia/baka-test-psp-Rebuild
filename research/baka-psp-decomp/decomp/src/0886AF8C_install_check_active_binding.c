typedef struct {s32 id;u8 data[20];} Entry;
extern Entry asset_file_manifest[1];
extern u8 system_save_live[],game_runtime_flags[];
extern s32 asset_check_install_binding(s32,u8);
s32 install_check_active_binding(u8 a){if(game_runtime_flags[0x49]&&system_save_live[0x15fc]){s32 count=0,i;for(i=0;i<1;i++){if(!asset_check_install_binding(asset_file_manifest[i].id,a))break;count++;}if(count==1)return 1;system_save_live[0x15fc]=0;}return 0;}