typedef struct Ctx{char pad[56];s32 initialized;} Ctx;
typedef struct File {void*ptr;s32 count,zero;s16 flags,other;void*buffer;s32 size,zero2; s32 cookie; s32(*read)(s32,void*,s32);char pad[12];s32 x30,x34;void*x38;s32 x3c;char pad2[20];Ctx*ctx;} File;
extern Ctx*libc_default_reent;
extern void stdio_init_standard_streams(Ctx*);
extern s32 stdio_fflush(File*);
extern void stdio_make_buffer(File*),stdio_flush_walk_callback(void);
extern void stdio_walk_streams(Ctx*,void(*)(void));
s32 stdio_refill(File*p){
if(p->ctx==0)p->ctx=libc_default_reent;
if(p->ctx->initialized==0)stdio_init_standard_streams(p->ctx);
p->count=0;
if(p->flags&0x20)return -1;
if(!(p->flags&4)){
 if(!(p->flags&0x10))return -1;
 if(p->flags&8){if(stdio_fflush(p))return -1;p->flags&=~8;p->zero=0;p->zero2=0;}
 p->flags|=4;
}else if(p->x30 && (p->count=p->x3c)!=0){p->ptr=p->x38;return 0;}
if(!p->buffer)stdio_make_buffer(p);
if(p->flags&3)stdio_walk_streams(p->ctx,stdio_flush_walk_callback);
p->ptr=p->buffer;
p->count=p->read(p->cookie,p->buffer,p->size);
p->flags&=~0x2000;
if(p->count<=0){if(p->count==0)p->flags|=0x20;else{s32 f=p->flags|0x40;p->count=0;p->flags=f;}return -1;}return 0;}