extern int gzip_parse_header(int,int,int*,int*,int,int);
int gzip_get_comment(int a){int v;return gzip_parse_header(a,0,0,&v,0,0)<0?0:v;}
extern unsigned char extras_menu_state[],extras_gallery_pair_descriptors[];
extern void *libc_copy_bytes(void*,const void*,unsigned int);
void extras_validate_selection(unsigned char a,unsigned short b,unsigned short(*f)(unsigned char,unsigned char)){
unsigned char *p=extras_menu_state+a*0x154;
*(volatile unsigned short*)(p+0x2e)=f(p[0x26],p[0x27]);
if(*(volatile unsigned short*)(p+0x2e)>=b){p[0x26]=0;p[0x27]=0;*(unsigned short*)(p+0x2e)=0;}}
void extras_gallery_reset_pair_view(void){unsigned char *p=extras_menu_state;libc_copy_bytes(p+0x550,extras_gallery_pair_descriptors+(*(unsigned short*)(p+0x5e2))*16,16);*(short*)(p+0x118)=0;*(short*)(p+0x11a)=0;}
int extras_step_selection(unsigned char*p,unsigned char n,signed char d){int last=n-1;int r=0;*p+=d;if(last<*p){d=d>0?0:last;*p=d;r=1;}return r;}