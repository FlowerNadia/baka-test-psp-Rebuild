typedef struct {u32 mode,attr;u64 size;u8 rest[72];} Stat;
typedef struct {s32 type;char name[16];u32 size;} File;
extern File asset_file_manifest[];
extern char install_game_id[],install_directory_name[],install_file_path_format[],memory_stick_savedata_root[],install_sfo_path_format[];
extern void *memset(void*,s32,u32);
extern s32 libc_sprintf(char*,const char*,...);
extern s32 sceIoGetstat(const char*,Stat*);
s32 asset_verify_listed_file(void){char path[64];Stat st;File *f;char *name; s32 i;
memset(path,0,64);libc_sprintf(path,install_sfo_path_format,memory_stick_savedata_root,install_game_id,install_directory_name);
if(sceIoGetstat(path,&st)!=0)return -1;
for(i=0;i<1;i++){memset(path,0,64);libc_sprintf(path,install_file_path_format,memory_stick_savedata_root,install_game_id,install_directory_name,asset_file_manifest[i].name);
if(sceIoGetstat(path,&st)!=0)return -1;
if(st.size!=asset_file_manifest[i].size)return -1;
}
return 1;}