s32 sceIoWrite(s32,void*,s32);
s32 sceKernelStdin(void),sceKernelStdout(void),sceKernelStderr(void);
s32 psp_write_mapped_fd(s32 fd,void*buf,s32 size) {
 s32 handle,r;
 switch(fd) {
 default:handle=fd;break;
 case 2:handle=sceKernelStderr();break;
 case 0:handle=sceKernelStdin();break;
 case 1:handle=sceKernelStdout();break;
 }
 r=-9;
 if(handle>=0) r=sceIoWrite(handle,buf,size);
 return r;
}
void adxsjd_set_header_callback(s32*p,s32 a,s32 b) {p[20]=a;p[21]=b;}
void adxsjd_set_sample_limit_callback(s32*p,s32 a,s32 b) {p[18]=a;p[19]=b;}
