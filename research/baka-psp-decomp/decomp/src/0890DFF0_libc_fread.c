typedef struct {u8 *ptr;s32 count;} FileRead;
extern s32 stdio_refill(FileRead*);
extern void libc_copy_bytes_forward(void*,void*,u32);
static inline s32 clamp_count(FileRead *f,u32 r,u32 *t,u8 *d,u8 **o){s32 a=0;if(f->count>=0)a=f->count;*t=r;*o=d;return a;}
u32 libc_fread(u8 *dest,u32 size,u32 num,FileRead *f){
 u32 remaining=num*size; u32 total; u8 *out; s32 avail;
 if(remaining==0)return 0;
 avail=clamp_count(f,remaining,&total,dest,&out);f->count=avail;
 while((u32)avail<remaining){
 libc_copy_bytes_forward(out,f->ptr,avail);out+=avail;f->ptr+=avail;remaining-=avail;
 if(stdio_refill(f)!=0)return (total-remaining)/size;
 avail=f->count;}
 libc_copy_bytes_forward(out,f->ptr,remaining);f->count-=remaining;f->ptr+=remaining;return num;
}