typedef struct{s32 mode;char name[20];} RemoveEntry;
extern RemoveEntry asset_file_manifest[];
extern char install_game_id[],install_directory_name[],install_file_path_format[],memory_stick_savedata_root[],D_80020321[];
extern void *memset(void*,s32,u32);
extern s32 libc_sprintf(char*,const char*,...);
extern s32 sceIoRemove(const char*);
s32 asset_remove_listed_file(void){char path[64];s32 i,r;
for(i=0;i<1;i++){memset(path,0,64);libc_sprintf(path,install_file_path_format,memory_stick_savedata_root,install_game_id,install_directory_name,asset_file_manifest[i].name);r=sceIoRemove(path);if(r!=0 && r!=(s32)D_80020321)return -1;}
return 1;}