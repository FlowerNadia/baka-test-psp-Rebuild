extern void sj_lock(void),sj_unlock(void),sj_release_runtime_ref(void);
extern void *memset(void*,s32,u32);
extern s32 D_08AE57B4;extern char D_08B211B0[];
void sjuni_finish(void){sj_lock();if(--D_08AE57B4==0)memset(D_08B211B0,0,0xC00);sj_unlock();sj_release_runtime_ref();}
extern char D_0895E4F0[];
void sj_write_hex7(s32 a,char*p){p[6]=D_0895E4F0[a&15];a>>=4;p[5]=D_0895E4F0[a&15];a>>=4;p[4]=D_0895E4F0[a&15];a>>=4;p[3]=D_0895E4F0[a&15];a>>=4;p[2]=D_0895E4F0[a&15];a>>=4;p[1]=D_0895E4F0[a&15];p[0]=D_0895E4F0[__builtin_allegrex_ext(a,4,4)];}
extern s32 D_0895E504[];
s32 sj_read_hex7(s8*p){return ((((((D_0895E504[p[0]]*16+D_0895E504[p[1]])*16+D_0895E504[p[2]])*16+D_0895E504[p[3]])*16+D_0895E504[p[4]])*16+D_0895E504[p[5]])*16+D_0895E504[p[6]]);}
typedef struct Obj Obj;typedef struct {void(*pad[3])(Obj*);void(*close)(Obj*);} Vtable;struct Obj{Vtable*vt;};
typedef struct {s8 active,flag;char pad[10];Obj*a,*b;} Holder;
void pspmout_destroy(Holder*p){if(p){if(p->flag)p->flag=0;p->active=0;if(p->a)p->a->vt->close(p->a);if(p->b)p->b->vt->close(p->b);memset(p,0,0x1100);}}