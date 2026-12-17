typedef struct {s32 w[0xE9];} Save;
extern Save screenshot_params;
extern char screenshot_game_id[],screenshot_name_prefix[],screenshot_title_utf8[],screenshot_icon_path[],screenshot_picture_path[];
extern void memset(void*,s32,s32),psp_utility_init_header(void*,s32),libc_copy_cstring_padded(void*,void*,s32);
extern s32 libc_cstring_length(void*);
extern void *sceGeEdramGetAddr(void);
#define W(o) screenshot_params.w[(o)/4]
#define B(o) *((u8*)&screenshot_params+(o))
#define P(o) ((u8*)&screenshot_params+(o))
void screenshot_init_params(u8 a){
memset(&screenshot_params,0,932);psp_utility_init_header(&screenshot_params,932);
if(a==1){W(0x30)=100;return;}else if(a==3){W(0x30)=101;return;}else if(a==2){W(0x30)=102;}else if(a==0){W(0x30)=0;}
W(0x38)=2;W(0x3c)=100;W(0x40)=(s32)sceGeEdramGetAddr();W(0x44)=512;W(0x48)=3;W(0x4c)=0;W(0x50)=0;W(0x54)=480;W(0x58)=272;
libc_copy_cstring_padded(P(0x5c),screenshot_game_id,10);B(0x65)=0;
libc_copy_cstring_padded(P(0x68),screenshot_name_prefix,192);B(0x127)=0;W(0x128)=1;
libc_copy_cstring_padded(P(0x130),screenshot_title_utf8,128);B(0x1af)=0;W(0x1b0)=5;W(0x1b4)=0;
libc_copy_cstring_padded(P(0x1b8),screenshot_icon_path,64);B(0x1f7)=0;W(0x1f8)=libc_cstring_length(screenshot_icon_path);W(0x1fc)=0x4dec;
libc_copy_cstring_padded(P(0x200),screenshot_picture_path,64);B(0x23f)=0;W(0x240)=libc_cstring_length(screenshot_picture_path);W(0x244)=0x286fc;W(0x248)=1;
}