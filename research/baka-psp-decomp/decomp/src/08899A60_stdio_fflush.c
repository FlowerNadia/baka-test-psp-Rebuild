typedef struct Reent {u8 p[0x38];s32 initialized;} Reent;
typedef struct Stream {u8 *position;u32 p4;s32 remaining;s16 flags;s16 pad;u8 *base;s32 size;u32 p18;s32 cookie;u32 p20;s32 (*write)(s32,u8*,s32);u8 p28[0x54-0x28];Reent *reent;} Stream;
extern Reent *libc_default_reent;
extern void stdio_init_standard_streams(Reent *);
extern s32 stdio_walk_streams(Reent*,s32(*)(Stream*));
s32 stdio_fflush(Stream *s) {
Reent *r;s32 left,n,space;u8 *p;s16 flags;
if(!s)return stdio_walk_streams(libc_default_reent,stdio_fflush);
r=s->reent;if(!r){r=libc_default_reent;s->reent=r;}
if(!r->initialized)stdio_init_standard_streams(r);
flags=s->flags;
if(flags&8){
p=s->base;
if(p){
left=s->position-p;s->position=p;
space=0;if(!(flags&3))space=s->size;s->remaining=space;
while(left>0){
n=s->write(s->cookie,p,left);left-=n;
if(n<=0){s->flags|=0x40;return -1;}
p+=n;
}
}
}
return 0;
}