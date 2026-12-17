void *memset(void*a,s32 b,u32 n){s8*p=a;while(n--)*p++=b;return a;}
s8 *libc_copy_bytes(s8*a,s8*b,s32 n){s8*p=a;void*r=a;while(n--)*p++=*b++;return r;}
typedef void (*CB)();typedef void (*End)(void*,void*);
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void *libc_default_reent;
extern void psp_libc_low_level_exit(s32);
extern void *libc_malloc(u32);
void libc_exit(s32 a){void *node,*q; s32 i;CB cb;End end;node=F(libc_default_reent,void*,0x148);if(node)do{i=F(node,s32,4)-1;if(i>=0){q=(char*)node+i*4;do{cb=F(q,CB,8);cb(cb);i--;q=(char*)q-4;}while(i>=0);}node=F(node,void*,0);}while(node);end=F(libc_default_reent,End,0x3c);if(end)end(libc_default_reent,end);psp_libc_low_level_exit(a);}
s32 libc_atexit(s32 cb){volatile s32 saved;void *p=F(libc_default_reent,void*,0x148);s32 *count;if(!p){p=(char*)libc_default_reent+0x14c;F(libc_default_reent,void*,0x148)=p;}if(F(p,s32,4)>=32){saved=cb;p=libc_malloc(0x88);cb=saved;if(!p)return -1;F(p,s32,4)=0;F(p,void*,0)=F(libc_default_reent,void*,0x148);F(libc_default_reent,void*,0x148)=p;} count=(s32*)((char*)p+4);{s32 i=*count;void*slot=(char*)p+i*4;*count=i+1;F(slot,s32,8)=cb;}return 0;}