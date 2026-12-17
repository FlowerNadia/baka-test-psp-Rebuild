typedef struct StreamSetup {u8*ptr;s32 read,write;s16 flags,fd;u8*base;s32 size,offset;u8 pad[0x38];struct ReentSetup*reent;} StreamSetup;
typedef struct ReentSetup {u8 pad[0x38];s32 initialized;} ReentSetup;
extern ReentSetup*libc_default_reent;
extern void stdio_init_standard_streams(ReentSetup*),stdio_make_buffer(StreamSetup*);
s32 stdio_prepare_write(StreamSetup*p){ReentSetup*r=p->reent;if(!r){r=libc_default_reent;p->reent=r;}if(!r->initialized)stdio_init_standard_streams(r);if(!(p->flags&8)){if(!(p->flags&16))return -1;if(p->flags&4){p->flags&=~0x24;p->read=0;p->ptr=p->base;}p->flags|=8;}if(!p->base)stdio_make_buffer(p);if(p->flags&1){p->write=0;p->offset=-p->size;}else{p->write=(p->flags&2)?0:p->size;}return 0;}