typedef struct {char *data;s32 size;} Buf8;
extern void *memset(void*,s32,u32);
extern s32 crw_strncpy_ignoring_capacity(void*,s32,s32,s32);
extern char D_0895E4F0[];
void sj_init_tagged_block(Buf8*p,s32 arg){s32 a;char*d;memset(p->data,0,p->size);crw_strncpy_ignoring_capacity(p->data,8,arg,7);a=p->size-16;d=p->data;d[14]=D_0895E4F0[a&15];a>>=4;d[13]=D_0895E4F0[a&15];a>>=4;d[12]=D_0895E4F0[a&15];a>>=4;d[11]=D_0895E4F0[a&15];a>>=4;d[10]=D_0895E4F0[a&15];a>>=4;d[9]=D_0895E4F0[a&15];d[8]=D_0895E4F0[__builtin_allegrex_ext(a,4,4)];}