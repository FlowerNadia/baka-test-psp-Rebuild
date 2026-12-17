extern void *memset(void*,s32,u32);
extern s32 libc_format_bounded(char*,u32,const char*,const char*,const char*);
extern char disc_path_join_format[],disc_data_directory[],current_data_directory[];
extern char * volatile asset_file_state;
typedef struct {u32 mode,attr;s64 size;u8 rest[72];} LocalStat;
extern s32 sceIoGetstat(const char*,LocalStat*);
s32 asset_stat_file_size(s32 a){char path[64];LocalStat st;memset(path,0,64);if(a<13)libc_format_bounded(path,64,disc_path_join_format,current_data_directory,asset_file_state+a*24);else libc_format_bounded(path,64,disc_path_join_format,disc_data_directory,asset_file_state+a*24);switch(sceIoGetstat(path,&st)){case 0:return st.size;default:return 0;}}
