typedef struct FileObj {u8 pad[12];s16 flags,fd;u8 pad10[12];struct FileObj*self;void(*read)(void);void(*write)(void);void(*seek)(void);void(*close)(void);u8 pad30[36];s32 handle;} FileObj;
extern FileObj *stdio_reserve_stream(s32);
extern s32 stdio_parse_open_mode(s32,s32,s32*),libc_open_reentrant(s32,s32,s32,s32);
extern void stdio_fd_read(void),stdio_fd_write(void),stdio_fd_seek(void),stdio_fd_close(void),libc_fseek(FileObj*,s32,s32);
FileObj *libc_fopen_reentrant(s32 a,s32 b,s32 c){
s32 mode; s32 f,fd; FileObj*p;
f=stdio_parse_open_mode(a,c,&mode);
if(f!=0){p=stdio_reserve_stream(a);
if(p!=0){fd=libc_open_reentrant(p->handle,b,mode,0x1b6);
if(fd>=0){p->flags=f;p->fd=fd;p->self=p;p->read=stdio_fd_read;p->write=stdio_fd_write;p->seek=stdio_fd_seek;p->close=stdio_fd_close;
if(p->flags&0x100)goto callback;goto success;
}p->flags=0;}}
return 0;
callback:libc_fseek(p,0,2);
success:return p;
}