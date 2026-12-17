#define FIELD(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 libc_cstring_length(const char*);extern s32 stdio_write_vectors(void*,void*);
extern char D_08949528[];
static inline s32 writev(void*p,void*q){return stdio_write_vectors(p,q);}
typedef struct {s32 a,b; void *stream;} OutputCtx;
s32 libc_puts_reentrant(OutputCtx*p,const char*s){struct{void*p;s32 count,total;}q;struct{const char*s;s32 n;char*e;s32 one;}v;s32 n=libc_cstring_length(s),r;v.s=s;v.n=n;v.e=D_08949528;v.one=1;q.total=n+1;q.p=&v;q.count=2;r=10;if(writev(p->stream,&q))r=-1;return r;}