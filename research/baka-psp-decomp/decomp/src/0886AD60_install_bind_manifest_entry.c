typedef struct {s32 handle;char name[20];} FileRec;
extern FileRec asset_file_manifest[];
extern char install_game_id[],install_directory_name[],install_file_path_format[],memory_stick_savedata_root[];
typedef struct {char pad[56];s32(*name)(s32,char*,s32);} Ops;
extern Ops asset_file_callbacks;
extern s32 asset_bind_archive(s32,char*,s32,s32);
extern s32 asset_bind_path_pair(s32,char*,char*,s32,s32);
extern void asset_release_binding(s32);
extern s32 asset_check_install_binding(s32,s32);
extern s32 libc_sprintf(char*,char*,...);
extern void *memset(void*,s32,u32);
u32 install_bind_manifest_entry(u8 id,u8 mode){
 char name[64],path[64];
 s32 off=id*24;
 FileRec *p=&asset_file_manifest[id];
 asset_release_binding(p->handle);
 memset(name,0,64);memset(path,0,64);
 asset_file_callbacks.name(p->handle,name,1);
 libc_sprintf(path,install_file_path_format,memory_stick_savedata_root,install_game_id,install_directory_name,(char*)(off+(u32)&asset_file_manifest[0].name));
 if(mode){
 if(!asset_bind_path_pair(p->handle,path,name,1,1)||!asset_check_install_binding(p->handle,1)){
 asset_release_binding(p->handle);asset_bind_archive(p->handle,name,1,1);
fail:return -1;
 }return 1;
 }
 if(!asset_bind_archive(p->handle,name,1,1))goto fail;
 return 1;
}