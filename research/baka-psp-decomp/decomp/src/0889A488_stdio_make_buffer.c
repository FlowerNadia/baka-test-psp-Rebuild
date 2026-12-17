typedef struct Env{u8 pad[60];void (*cb)(void);}Env;
typedef struct File{void*cur;s32 a,b;s16 flags,fd;void*base;s32 size;u8 p18[16];void(*read)(void);u8 p2c[23];u8 small;u8 p44[8];s32 chunk;s32 p50;Env*env;}File;
extern s32 psp_isatty_true_stub(s16);extern void*libc_malloc_r(Env*,s32);extern s32 libc_fstat_reentrant(Env*,s16,void*);extern void stdio_flush_context(void),stdio_fd_seek(void);
static inline void setchunk(File*p){p->chunk=0x400;}
void stdio_make_buffer(File*p){
u32 st[15];volatile s32 saved;void*buf=0;s32 tty=0,mode;s32 flags=p->flags;
if(flags&2){p->cur=&p->small;p->base=&p->small;p->size=1;return;}
if(p->fd<0 || libc_fstat_reentrant(p->env,p->fd,st)<0){flags=p->flags;flags|=0x800;tty=0;p->flags=flags;}
else{
mode=st[1]&0xf000;tty=mode==0x2000;
if(mode==0x8000 && p->read==stdio_fd_seek){flags=p->flags;flags|=0x400;p->flags=flags;{s32 chunk=0x400;p->chunk=chunk;}}else {flags=p->flags;flags|=0x800;p->flags=flags;}
}
{saved=tty;buf=libc_malloc_r(p->env,0x400);tty=saved;
if(!buf){p->flags|=2;p->cur=&p->small;p->base=&p->small;p->size=1;}
else{
p->env->cb=stdio_flush_context;p->cur=buf;p->flags|=0x80;p->base=buf;{s32 size=0x400;p->size=size;}
if(tty && psp_isatty_true_stub(p->fd))p->flags|=1;
}}
}