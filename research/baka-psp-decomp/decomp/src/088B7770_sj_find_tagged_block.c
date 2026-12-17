typedef struct {s8 *data;u32 size;} Buf;
typedef struct {s8 *data;s32 size;} Out;
extern s32 D_0895E504[];
extern s32 libc_strncmp(const void*,const void*,s32);
static inline s32 hex(s8*p){s32 n=D_0895E504[p[8]];n=(n<<4)+D_0895E504[p[9]];n=(n<<4)+D_0895E504[p[10]];n=(n<<4)+D_0895E504[p[11]];n=(n<<4)+D_0895E504[p[12]];n=(n<<4)+D_0895E504[p[13]];n=(n<<4)+D_0895E504[p[14]];return n;}
s8 *sj_find_tagged_block(Buf*b,const void*name,const void*stop,Out*out){
s8 *p,*end;out->data=0;out->size=0;end=b->data+b->size;p=b->data;
while(p<end){
if(libc_strncmp(p,name,7)==0){out->data=p+16;out->size=hex(p);break;}
if(stop&&libc_strncmp(p,stop,7)==0)return 0;
p+=hex(p)+16;
}if(p<end)return p;return 0;
}