extern s32 pspci_async_enabled,pspci_umd_wait_abort;
s32 pspci_open_with_hooks(s32,s32,s32,s32);s32 sceUmdGetDriveStat(void);s32 sceUmdWaitDriveStat(s32);s32 adx_get_group4_thread_priority(void);s32 sceIoChangeAsyncPriority(s32,s32);
static inline s32 finish_io(s32 result){pspci_umd_wait_abort=1;return result;}
s32 pspci_open_with_umd_retry(s32 a,s32 b,s32 c,s32 d){s32 r,e,result; u32 retry=d==2;
for(;;){r=pspci_open_with_hooks(a,b,c,d);if(((u32)r>>31)&retry){if(sceUmdGetDriveStat()&32)break;e=sceUmdWaitDriveStat(32);if(e<0){return finish_io(e);}}else break;}
if(r>=0&&pspci_async_enabled==1)sceIoChangeAsyncPriority(r,adx_get_group4_thread_priority());
return r;}