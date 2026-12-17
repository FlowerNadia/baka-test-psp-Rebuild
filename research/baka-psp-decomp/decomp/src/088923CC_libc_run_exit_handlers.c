extern s32 sceKernelStdin(void),sceKernelStdout(void),sceKernelStderr(void);
extern s32 sceIoRead(s32,void*,s32);
s32 psp_read_mapped_fd(s32 fd,void *buf,s32 n){s32 r;switch(fd){case 0:fd=sceKernelStdin();break;case 1:fd=sceKernelStdout();break;case 2:fd=sceKernelStderr();break;}r=-9;if(fd>=0)r=sceIoRead(fd,buf,n);return r;}
s32 psp_store_minus_one_stub(s32*p){*p=-1;return 0;}
extern void *libc_default_reent;
void *libc_get_reent(void){return libc_default_reent;}
typedef void (*CB)(); typedef void (*End)(void*,void*);
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
void libc_run_exit_handlers(void *a){void *p=a,*node,*q; s32 i;void (*cb)();void (*end)(void*,void*);
if(!a)p=libc_default_reent;
node=F(p,void*,0x148);
if(node)do{i=F(node,s32,4)-1;if(i>=0){q=(char*)node+i*4;do{cb=F(q,CB,8);cb(cb);i--;q=(char*)q-4;}while(i>=0);}node=F(node,void*,0);}while(node);
end=F(p,End,0x3c);if(end)end(p,end);
}