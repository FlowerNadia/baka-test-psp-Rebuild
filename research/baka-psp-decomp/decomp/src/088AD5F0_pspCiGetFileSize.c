extern char D_08AE34D0[],pspci_resolved_path[];extern s32 D_0895E368,D_0895E36C,D_08AE34C8;
extern void(*pspci_error_callback)(s32,char*,s32);extern s32 pspci_error_context;
extern char D_0894BB10[],D_0894BB3C[],D_0894BB60[],D_0894BB84[],D_0894BBB8[],D_0894BBE8[];
void libc_copy_cstring(char*,char*);void pspci_lookup_preopened(char*,s32*);void pspci_build_path(char*,char*);s32 pspci_classify_device(char*);s32 pspci_open_with_umd_retry(char*,s32,s32,s32);
s64 pspci_seek_and_wait(void*,s64,s32);s32 sceIoClose(s32);void adx_log_mode_zero(char*,...);void pspci_report_errorf(s32,char*,...);
static inline s64 query_length(void*context){s64 length=pspci_seek_and_wait(context,0,0);if(length>=0){length=pspci_seek_and_wait(context,0,2);s64 pos=pspci_seek_and_wait(context,0,0);if(pos<0)length=-1;}return length;}
s64 pspCiGetFileSize(char*name){
s32 info[4],fd,mode,ret;s64 length,pos;char*context;
if(!name){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BBE8,0);return 0;}
{
libc_copy_cstring(D_08AE34D0,name);pspci_lookup_preopened(name,info);if(info[1]){length=info[1];goto done;}
pspci_build_path(name,pspci_resolved_path);mode=pspci_classify_device(pspci_resolved_path);*(s32*)(D_08AE34D0-24)=mode;
fd=pspci_open_with_umd_retry(pspci_resolved_path,D_0895E36C,D_0895E368,mode);context=D_08AE34D0-64;*(s32*)(D_08AE34D0-8)=fd;
if(fd<0){pspci_report_errorf(0,D_0894BBB8,fd,pspci_resolved_path);return 0;}
length=query_length(context);
if(length<0){adx_log_mode_zero(D_0894BB60,length);pspci_report_errorf(0,D_0894BB84,length);ret=sceIoClose(D_08AE34C8);if(ret)adx_log_mode_zero(D_0894BB3C,ret);return 0;}
ret=sceIoClose(D_08AE34C8);
if(ret){adx_log_mode_zero(D_0894BB3C,ret);if(ret==(s32)0x80020323)goto close_error;}
if((u32)ret>>31){close_error:if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BB10,0);return 0;}
done:return length;
}
}
