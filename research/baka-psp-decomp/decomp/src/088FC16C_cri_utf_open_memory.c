extern s32 D_08AE7BB4;
void cri_utf_set_alloc_error_reporting(s32 a){D_08AE7BB4=a;}
extern s32 cri_utf_create_table(s32,s32,s32,s32);
s32 cri_utf_open_memory(s32 a,s32 b,s32 c){return cri_utf_create_table(a,1,b,c);}
typedef struct {s32 (*fn)(s32,s32,s32,s32,s32);s32 unk,user;} Callback;
s32 cri_utf_alloc(Callback *,s32,s32,s32,s32) __attribute__((noinline));
s32 cri_utf_alloc_default_mode(Callback *p,s32 b,s32 c,s32 d){return cri_utf_alloc(p,b,c,d,1);}
s32 cri_utf_alloc(Callback *p,s32 b,s32 c,s32 d,s32 e){return p->fn(p->user,b,c,d,e);}