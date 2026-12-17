extern void audio_register_stream_banks(void),audio_unregister_stream_banks(void);
extern s32 asset_poll_bind(s32),asset_bind_archive(s32,void*,s32,s32),asset_bind_path_pair(s32,void*,void*,s32,s32),asset_check_install_binding(s32,s32);
extern void asset_release_binding(s32),libc_sprintf(void*,const char*,const char*,const char*,const char*,const char*),memset(void*,s32,s32);
typedef struct {s32 id; char name[20];} SaveEntry;
extern SaveEntry asset_file_manifest[];
extern struct {char pad[56]; void (*get)(s32,void*,s32);} asset_file_callbacks;
extern char install_file_path_format[],memory_stick_savedata_root[],install_game_id[],install_directory_name[];
extern u8 install_bind_phase,install_bind_entry_index;
s32 install_bind_manifest_tick(u8 arg0){
char sp[64],sp40[64]; s32 r; s32 n1,n2; s32 next1,next2;
if(install_bind_entry_index<1){
memset(sp,0,64);memset(sp40,0,64);
asset_file_callbacks.get(asset_file_manifest[install_bind_entry_index].id,sp,1);
libc_sprintf(sp40,install_file_path_format,memory_stick_savedata_root,install_game_id,install_directory_name,asset_file_manifest[install_bind_entry_index].name);
}
switch(install_bind_phase){
case 0:audio_unregister_stream_banks();install_bind_entry_index=0;install_bind_phase++;break;
case 1:asset_release_binding(asset_file_manifest[install_bind_entry_index].id);
if(arg0){if(asset_bind_path_pair(asset_file_manifest[install_bind_entry_index].id,sp40,sp,1,0))install_bind_phase=3;
else{asset_release_binding(asset_file_manifest[install_bind_entry_index].id);install_bind_phase=80;}}else install_bind_phase++;break;
case 2:case 80:if(asset_bind_archive(asset_file_manifest[install_bind_entry_index].id,sp,1,0))install_bind_phase++;break;
case 3:case 81:r=asset_poll_bind(asset_file_manifest[install_bind_entry_index].id);
if(r>0)install_bind_phase=install_bind_phase==81?90:install_bind_phase+1;
else if(r<0){asset_release_binding(asset_file_manifest[install_bind_entry_index].id);install_bind_phase=80;}break;
case 4:if(arg0){if(asset_check_install_binding(asset_file_manifest[install_bind_entry_index].id,1)){
next1=1;n1=install_bind_entry_index+1;install_bind_entry_index=n1;if((n1&255)>0)next1=(install_bind_phase+1)&255;install_bind_phase=next1;
}else{asset_release_binding(asset_file_manifest[install_bind_entry_index].id);install_bind_phase=80;}}
else{next2=1;n2=install_bind_entry_index+1;install_bind_entry_index=n2;if((n2&255)>0)next2=(install_bind_phase+1)&255;install_bind_phase=next2;}break;
case 5:case 90:audio_register_stream_banks();install_bind_entry_index=0;
if(install_bind_phase==90){install_bind_phase=0;return -1;}install_bind_phase=0;return 1;
default:install_bind_phase=0;install_bind_entry_index=0;
}return 0;
}