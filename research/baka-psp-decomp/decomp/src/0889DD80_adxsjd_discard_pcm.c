#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef struct {void *data; s32 count;} Buf;
typedef void(*Get)(void*,s32,s32,Buf*);
typedef void(*Put)(void*,s32,Buf*);
void adxsjd_discard_pcm(void*a){Buf b;s32 i=0,n=F(a,s32,0xAC)*2,h;u32 c=F(a,u8,2);void**p;void*o;if((s8)c>0){p=(void**)((char*)a+12);do{o=*p;i++;F(F(o,void*,0),Get,24)(o,1,0x7fffffff,&b);n=n<b.count?n:b.count;o=*p;p++;F(F(o,void*,0),Put,28)(o,1,&b);c=F(a,u8,2);}while(i<(s8)c);}h=n/2;n=h*2;if(n>0){i=0;if((s32)((u32)c<<24)>>24 > 0){p=(void**)((char*)a+12);do{o=*p;i++;F(F(o,void*,0),Get,24)(o,1,n,&b);o=*p;p++;F(F(o,void*,0),Put,32)(o,0,&b);}while(i<F(a,s8,2));}F(a,s32,0xAC)-=h;}}