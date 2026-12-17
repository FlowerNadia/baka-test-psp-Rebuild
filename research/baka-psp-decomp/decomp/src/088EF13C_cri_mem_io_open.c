extern s32 libc_cstring_length(const char*);
extern s32 cri_mem_io_parse_hex(const char*,s32,s32*);
extern void *cri_io_alloc_handle(u32*);
extern s32 cri_io_free_handle(void*);
extern void *cri_memset(void*,s32,u32);
extern s32 cri_report_error(s32,const char*);
extern s32 cri_report_error_code(s32,const char*,s32);
extern char D_08952F44[],D_08952F68[],D_08952F8C[],D_08952FE4[];
/* Hypothesis: may_alias handle type reproduces the proven no-strict-aliasing store ordering locally. */
typedef struct {s32 address; s32 pad; s64 size; s32 more[2];} __attribute__((may_alias)) MemHandle;
s32 cri_mem_io_open(char *a,s32 b,s32 c,MemHandle **out){
s32 len,n,address,size;u32 capacity;MemHandle *h;
if((a==NULL)|(out==NULL)){cri_report_error_code(0,D_08952FE4,-2);return -1;}
len=libc_cstring_length(a);
address=cri_mem_io_parse_hex(a+10,len-10,&n);
if(!address){cri_report_error(0,D_08952F44);return -1;}
size=cri_mem_io_parse_hex(a+n+11,len-n-11,&n);
if(size<0||n<=0){cri_report_error(0,D_08952F68);return -1;}
h=cri_io_alloc_handle(&capacity);
if(!h||capacity<24){cri_report_error(0,D_08952F8C);if(h)cri_io_free_handle(h);return -1;}
cri_memset(h,0,24);h->address=address;h->size=size;*out=h;return 0;}