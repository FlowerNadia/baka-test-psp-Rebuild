/* identical to libc_lseek_reentrant (matched), with its names changed by decompdecomp */
extern s32 libc_fd_errno;
s32 psp_write_mapped_fd(s32,s32,s32);s32 psp_fstat_char_device_stub(s32,s32);
s32 libc_write_reentrant(s32*p,s32 a,s32 b,s32 c){s32 r;libc_fd_errno=0;r=psp_write_mapped_fd(a,b,c);if(r==-1 && libc_fd_errno)*p=libc_fd_errno;return r;}
s32 libc_fstat_reentrant(s32*p,s32 a,s32 b){s32 r;libc_fd_errno=0;r=psp_fstat_char_device_stub(a,b);if(r==-1 && libc_fd_errno)*p=libc_fd_errno;return r;}
typedef struct{u8 pad[0xc];s16 flags,fd;u8 pad10[0x40];s32 pos;s32 *err;} IOA;
void stdio_fd_seek(IOA*p,s32 a,s32 b){s32 r=libc_write_reentrant(p->err,p->fd,a,b);s16 flags=p->flags;if(r==-1){p->flags=flags&~0x1000;return;}p->flags=flags|0x1000;p->pos=r;}