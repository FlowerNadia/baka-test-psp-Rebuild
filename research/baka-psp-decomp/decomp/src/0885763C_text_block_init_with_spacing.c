#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 text_block_append_group(void*,u8,u16*,s16,s16);
extern void text_block_init(void*,u8,u8,s16,s16,u16);
void text_block_append_string(void*p,u8 mode,u16 id,s16 x,s16 y){u16 ids[4]={0,65535,65535,65535};ids[0]=id;text_block_append_group(p,mode,ids,x,y);}
u8 text_block_count_strings(char*p,u8 n){s32 i=0;u8 result=0;p+=n*20;do{if(F(p,u16,24)>=129)break;result++;i++;p+=2;}while(i<4);return result;}
s32 text_block_append_group(void*p,u8 mode,u16*ids,s16 x,s16 y){u8 n=F(p,u8,3);if(n<32){char*entry=(char*)p+n*20;char*dst=entry;s32 i;F(entry,s16,36)=x;F(entry,s16,38)=y;i=0;do{F(dst,u16,24)=*ids;F(entry,u8,32+i)=mode;i++;ids++;dst+=2;}while(i<4);F(p,u8,3)=n+1;return 1;}return 0;}
void text_block_init_with_spacing(void*p,u8 a,u8 b,s16 x,s16 y,s16 z,s16 w,u16 id){text_block_init(p,a,b,x,y,id);F(p,s16,0x294)=z;F(p,s16,0x296)=w;}