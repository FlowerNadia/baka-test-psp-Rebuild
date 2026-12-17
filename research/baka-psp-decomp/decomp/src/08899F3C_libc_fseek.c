typedef struct SeekReent { s32 err; u8 pad[0x34]; s32 initialized; } SeekReent;
typedef struct SeekFile {s32 pos,count,unused; s16 flags,fd; s32 buffer; s32 x14,x18,cookie; s32 x20,x24; s32 (*seek)(s32,s32,s32); s32 x2c,unget,x34,ungetpos,ungetcount,x40,x44,x48,blocksize,offset; SeekReent *reent;} SeekFile;
extern SeekReent *libc_default_reent;
s32 stdio_fflush(SeekFile*);
void stdio_init_standard_streams(SeekReent*);
void stdio_make_buffer(SeekFile*);
s32 stdio_refill(SeekFile*);
s32 libc_fstat_reentrant(SeekReent*,s32,void*);
s32 stdio_fd_seek(s32,s32,s32);
s32 libc_fseek(SeekFile *fp,s32 off,s32 whence){
s32 st[15];SeekReent *r; s32 (*seek)(s32,s32,s32);s32 have,cur,target,n,beg,delta,aligned;
r=fp->reent;if(!r){r=libc_default_reent;fp->reent=r;}
if(!r->initialized){stdio_init_standard_streams(r);r=fp->reent;}
if((fp->flags&0x100)&&(fp->flags&8))stdio_fflush(fp);
seek=fp->seek;if(!seek){r->err=0x1d;return -1;}else{
switch(whence){
case 1:
 stdio_fflush(fp);
 if(fp->flags&0x1000)cur=fp->offset;
 else {cur=seek(fp->cookie,0,1);if(cur==-1)return -1;}
 if(fp->flags&4){cur-=fp->count;if(fp->unget)cur-=fp->ungetcount;}
 else if(fp->flags&8){if(fp->pos)cur+=fp->pos-fp->buffer;}
 off+=cur;whence=0;have=1;break;
case 0: case 2: have=0;break;
default:r->err=0x16;return -1;
}
if(!fp->buffer)stdio_make_buffer(fp);
if(fp->flags&0x81a)goto dumb;
if(!(fp->flags&0x400)){
 if(seek!=stdio_fd_seek || fp->fd<0 || libc_fstat_reentrant(r,fp->fd,st) || (st[1]&0xf000)!=0x8000){
 fp->flags|=0x800;goto dumb;}
 fp->blocksize=0x400;fp->flags|=0x400;
}
if(!whence)target=off;else {if(libc_fstat_reentrant(r,fp->fd,st))goto dumb;target=st[4]+off;}
if(!have){
 if(fp->flags&0x1000)cur=fp->offset;
 else{cur=seek(fp->cookie,0,1);if(cur==-1)goto dumb;}
 cur-=fp->count;if(fp->unget)cur-=fp->ungetcount;
}
if(fp->unget){n=fp->ungetpos-fp->buffer;beg=cur+fp->count-n;n+=fp->ungetcount;}
else{n=fp->pos-fp->buffer;beg=cur-n;n+=fp->count;}
if(!(fp->flags&0x2000) && target>=beg && (u32)target<(u32)(beg+n)){
 delta=target-beg;fp->pos=fp->buffer+delta;fp->count=n-delta;fp->flags&=~0x20;return 0;}
aligned=target&~(fp->blocksize-1);
if(seek(fp->cookie,aligned,0)==-1)goto dumb;
fp->count=0;fp->flags&=~0x20;target-=aligned;
if(target){
 if(stdio_refill(fp) || (u32)fp->count<(u32)target)goto dumb;
 fp->pos+=target;fp->count-=target;
}
return 0;
dumb:
if(stdio_fflush(fp)==0 && seek(fp->cookie,off,whence)!=-1){
 fp->pos=fp->buffer;fp->count=0;fp->flags&=~0x20;return 0;}
return -1;
}}