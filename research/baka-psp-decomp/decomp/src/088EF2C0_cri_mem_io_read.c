typedef struct {char *data; s32 pad; s64 size; s64 read;} Buffer;
extern void cri_memcpy_if_fits(void*,u32,void*,u32);
s32 cri_mem_io_read(Buffer *b,s64 offset,s64 amount,void *dst,s64 capacity) {
s64 n; b->read=0;
n=amount<capacity?amount:capacity;
n=n < b->size-offset ? n : b->size-offset;
if(n>0){cri_memcpy_if_fits(dst,(u32)capacity,b->data+(s32)offset,(u32)n);b->read=n;}
return 0;
}