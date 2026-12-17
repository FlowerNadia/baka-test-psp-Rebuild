typedef struct Stream78 Stream78;
struct Stream78{u8 *ptr;s32 count;s32 write;s16 flags;s16 fd;u8 *base;s32 size;s32 line;u8 pad1[0x14];u8 *push;s32 pushsize;u8 *saved;s32 savedcount;u8 small[3];u8 pad2[0x11];struct Reent78 *ctx;};
typedef struct Reent78 {u8 pad[0x38];s32 init;} Reent78;
extern Reent78 *libc_default_reent;
extern char D_089562F0[];
extern s32 stdio_fflush(Stream78 *);
extern void stdio_init_standard_streams(Reent78 *);
extern void libc_write_fd(s32,char*,s32);
s32 libc_ungetc(s32 ch,Stream78 *f){
Reent78 *ctx;
u8 *p,*push;
if(ch==-1)return -1;
ctx=f->ctx;
if(!ctx){ctx=libc_default_reent;f->ctx=ctx;}
if(!ctx->init)stdio_init_standard_streams(ctx);
f->flags&=~32;
if(!(f->flags&4)){
if(!(f->flags&16))return -1;
if(f->flags&8){
if(stdio_fflush(f))return -1;
f->flags&=~8;f->write=0;f->line=0;
}
f->flags|=4;
}
push=f->push;
ch &=255;
if(push){
if(f->count>=f->pushsize){libc_write_fd(1,D_089562F0,68);return -1;}
p=f->ptr-1;*p=ch;f->ptr=p;f->count++;return ch;
}
p=f->ptr;
if(f->base && f->base<p && p[-1]==ch){f->ptr=p-1;f->count=f->count+1;return ch;}
f->savedcount=f->count;f->saved=p;f->push=f->small;f->pushsize=3;f->small[2]=ch;f->ptr=&f->small[2];f->count=1;
return ch;
}