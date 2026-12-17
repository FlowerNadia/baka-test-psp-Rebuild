typedef struct {u8 pad[0x26];u8 x,y;u8 pad2[6];u16 value;u8 rest[0x124];} Rec;
typedef struct {u8 pad[0x118];u16 a,b;u8 mid[0x434];u8 dst[16];u8 mid2[0x82];u16 index;} Glob;
extern u8 extras_menu_state[],extras_gallery_pair_descriptors[];
extern void *libc_copy_bytes(void*,const void*,unsigned int);
void extras_validate_selection(s32 a,s32 b,u16(*f)(u8,u8)){Rec*p=(Rec*)(extras_menu_state+(a&255)*340);p->value=f(p->x,p->y);if(p->value>=(b&65535)){p->x=0;p->y=0;p->value=0;}}
void extras_gallery_reset_pair_view(void){Glob*p=(Glob*)extras_menu_state;libc_copy_bytes(p->dst,extras_gallery_pair_descriptors+p->index*16,16);p->a=0;p->b=0;}
s32 extras_step_selection(u8*p,s32 n,s8 d){s32 last=(n&255)-1,r=0;u8 v=*p+d;u8 out;*p=v;if(last<(v&255)){out=0;if(d<=0)out=last&255;*p=out;r=1;}return r;}