extern void libc_copy_bytes(void*,void*,s32);
extern struct {u8 pad[8];u8*data;} savedata_work;
extern u8 save_slot_cache[];
extern u8 install_bindings_restored,install_saved_runtime_flag;
extern struct {u8 pad[0x15fc];u8 flag;} system_save_live;
extern struct {u8 pad[0x49];u8 flag;} game_runtime_flags;
extern s32 install_bind_manifest(u8);extern void asset_latch_install_warning_if_clear(s32);extern void asset_release_binding(s32);
typedef struct{s32 id;u8 pad[20];}Rec24;extern Rec24 asset_file_manifest[];
typedef struct{u8 data[40];}Item;typedef struct{u8 count,pad[3];Item items[5];}Items;
extern s32 board_player_has_any_flags(void*,s32);
void save_refresh_slot_cache(u8 id){u8*data=savedata_work.data+0x2000;if(id==255){libc_copy_bytes(save_slot_cache,data,8000);return;}s32 off=id*80;libc_copy_bytes(save_slot_cache+off,data+off,80);}void install_resume_bindings(u8 a){if(!a){if(install_bindings_restored==0){if(install_bind_manifest(system_save_live.flag)!=1){asset_latch_install_warning_if_clear(1);system_save_live.flag=0;}install_bindings_restored=1;}game_runtime_flags.flag=install_saved_runtime_flag;}}void install_suspend_bindings(u8 a){s32 i;Rec24*p;if(!a){if(system_save_live.flag){i=0;p=asset_file_manifest;do{asset_release_binding(p->id);i++;p++;}while(i<1);install_bindings_restored=0;}install_saved_runtime_flag=game_runtime_flags.flag;game_runtime_flags.flag=0;}}u8 board_players_count_active(Items*p){s32 i;u8 sum=0;for(i=0;i<p->count;i++)sum+=board_player_has_any_flags(&p->items[i],1);return sum;}