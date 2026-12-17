#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern char current_data_directory[],disc_data_directory[],D_0893B840[],disc_path_join_format[];
extern u8 *asset_file_state;
extern s32 libc_format_bounded(char*,u32,const char*,...);
extern s32 libc_sprintf(char*,const char*,...);
extern char *libc_copy_cstring(char*,const char*);
void set_data_directory(char*p){if(!p){libc_format_bounded(current_data_directory,64,D_0893B840,disc_data_directory);return;}libc_format_bounded(current_data_directory,64,D_0893B840,p);}
void asset_read_discard_metadata_word(s32 n){(void)F(asset_file_state+n*24,volatile s32,16);}
void asset_copy_file_path(s32 n,char*out,u8 flag){s32 offset=n*24;if(flag){libc_sprintf(out,disc_path_join_format,current_data_directory,asset_file_state+offset);return;}libc_copy_cstring(out,(char*)asset_file_state+offset);}
void fade_build_fullscreen_quad(void*p,s32 a){u32 color=0xffffff; s32 v=a; s32 i;u8*q;if(a<0)color=0;if(a<0)v=-a;color=((v&255)<<24)|color;
F(p,u32,4)=color;F(p,s16,0x18)=0;F(p,s16,8)=0;F(p,s16,0x38)=480;F(p,s16,0x28)=480;F(p,s16,0x2a)=0;F(p,s16,0xa)=0;F(p,s16,0x3a)=272;F(p,s16,0x1a)=272;F(p,s16,0x10)=0;F(p,s16,0)=0;F(p,s16,0x30)=480;F(p,s16,0x20)=480;F(p,s16,0x22)=0;F(p,s16,2)=0;F(p,s16,0x32)=272;F(p,s16,0x12)=272;
i=1;q=(u8*)p+16;do{F(q,u32,4)=color;i++;q+=16;}while(i<6);}