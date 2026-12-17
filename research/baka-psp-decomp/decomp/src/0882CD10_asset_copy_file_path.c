extern s32 D_FFFFFF;
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern char current_data_directory[],disc_data_directory[],D_0893B840[],disc_path_join_format[];
extern u8 * volatile asset_file_state;
extern s32 libc_format_bounded(char*,u32,const char*,...);
extern s32 libc_sprintf(char*,const char*,char*,void*);
extern char *libc_copy_cstring(char*,const char*);
void set_data_directory(char*p){if(!p){libc_format_bounded(current_data_directory,64,D_0893B840,disc_data_directory);return;}libc_format_bounded(current_data_directory,64,D_0893B840,p);}
typedef struct {s32 a[4];volatile s32 value;s32 b;} Entry;
void asset_read_discard_metadata_word(s32 n){Entry *p=(Entry*)asset_file_state;(void)p[n].value;}
void asset_copy_file_path(s32 n,char*out,s32 flag){if(flag&255){libc_sprintf(out,disc_path_join_format,current_data_directory,asset_file_state+n*24);return;}libc_copy_cstring(out,(char*)asset_file_state+n*24);}
void fade_build_fullscreen_quad(void*p,s32 a){u32 base=(u32)&D_FFFFFF; register s32 v; s32 i;void*q;u32 color;if(a<0)base=0;v=a;if(a<0)v=-a;color=((v&255)<<24)|base;
F(p,u32,4)=color;F(p,s16,0x18)=0;F(p,s16,8)=0;F(p,s16,0x38)=480;F(p,s16,0x28)=480;F(p,s16,0x2a)=0;F(p,s16,0xa)=0;F(p,s16,0x3a)=272;F(p,s16,0x1a)=272;F(p,s16,0x10)=0;F(p,s16,0)=0;F(p,s16,0x30)=480;F(p,s16,0x20)=480;F(p,s16,0x22)=0;F(p,s16,2)=0;F(p,s16,0x32)=272;F(p,s16,0x12)=272;
i=1;q=(u8*)p+16;do{F(q,u32,4)=color;i++;q+=16;}while(i<6);}