typedef struct FileHandle {u8 pad0[2];s8 type,status;u8 pad4[0x24];s32 kind;u8 pad2c[0xc];s32 fd;} FileHandle;
extern s32 pspci_umd_wait_abort;
extern s32 sceUmdGetDriveStat(void);
extern s32 sceUmdWaitDriveStat(s32);
extern s32 sceIoLseekAsync(s32,s64,s32);
extern s32 sceIoWaitAsyncCB(s32,volatile s64*);
static inline s64 widen(s32 x){union{s64 q;struct{u32 lo;s32 hi;}s;}v={0};v.s.hi=x>>31;v.s.lo=x;return v.q;}
s64 pspci_seek_and_wait(FileHandle *h,s64 offset,s32 whence){
 volatile s64 result; s64 value; s32 fd,err;
 if(h->kind==2){
  if(pspci_umd_wait_abort==1){value=-1;goto out;}
  if(!(sceUmdGetDriveStat()&32)){
   s32 umd=sceUmdWaitDriveStat(32);
   if(umd<0){value=widen(umd);pspci_umd_wait_abort=1;goto out;}
  }
 }
 fd=h->fd;
 err=sceIoLseekAsync(fd,offset,whence);
 if(err<0)goto error;
 err=sceIoWaitAsyncCB(fd,&result);
 if(err)goto error;
 value=result;
 check:if(value<0 && h->kind==3){h->status=-1;h->type=3;}
 out:return value;
 error:value=err;goto check;
}
