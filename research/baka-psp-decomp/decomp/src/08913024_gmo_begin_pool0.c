typedef void (*Callback)(void); void libc_malloc(void); void libc_free(void);
extern Callback D_0896303C,D_08963048; extern Callback D_08963038[2],D_08963044[2];
extern s32 D_08AEA588,D_08AEA58C; void gmo_begin_pool(s32,s32,s32);
void gmo_set_pool1_callbacks(Callback a,Callback b) { if(!a) a=libc_malloc; if(!b) b=libc_free; D_0896303C=a; D_08963048=b; }
void gmo_set_heap_callbacks(Callback a,Callback b) { if(!a) a=libc_malloc; if(!b) b=libc_free; D_08963038[0]=a; D_08963044[0]=b; D_08963038[1]=a; D_08963044[1]=b; }
void gmo_set_texture_callbacks(s32 a,s32 b) { D_08AEA588=a; D_08AEA58C=b; }
void gmo_begin_pool0(s32 a,s32 b) { gmo_begin_pool(0,a,b); }