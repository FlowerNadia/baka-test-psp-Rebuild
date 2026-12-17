extern s32 display_state[12], display_end_frame_hooks[16];
typedef struct {s32 a,b,c,d,e,f;} ConfigPair;
extern ConfigPair asset_file_state;
extern char disc_path_join_format[],current_data_directory[];
extern void psp_power_lock_once(void),psp_power_unlock_if_locked(void),asset_create_loaders(void);
extern void memset(void*,s32,s32),libc_format_bounded(char*,s32,char*,char*,...);
extern void asset_bind_archive(s32,char*,s32,s32);
void asset_set_file_table(s32 a,s32 b){asset_file_state.a=a;asset_file_state.b=b;}
void asset_bind_startup_archives(void){char buf[64];s32 i=0,off=0;psp_power_lock_once();do{memset(buf,0,64);libc_format_bounded(buf,64,disc_path_join_format,current_data_directory,asset_file_state.a+off);asset_bind_archive(i,buf,1,1);i++;off+=24;}while(i<3);psp_power_unlock_if_locked();asset_create_loaders();}
s32 display_get_opposite_buffer_offset(void){s32 r=0;if(display_state[2]==0)r=0x88000;return r;}
void display_set_end_frame_hook(s32 a,s32 b){display_end_frame_hooks[a]=b;}