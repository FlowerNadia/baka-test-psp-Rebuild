extern s32 cri_ms_suspend_requested,cri_psp_io_failure_mode;
void cri_ms_set_suspend_request(s32 a){cri_ms_suspend_requested=a;}
void cri_psp_io_set_failure_mode(s32 a){cri_psp_io_failure_mode=a;}
typedef struct {s32 a,b,c,d; u64 off; s32 e,f,g;} Info;
typedef struct {u8 pad[0x148];u64 off;} Obj;
s32 cpk_has_ready_toc(void); s32 cpk_toc_read_entry(void*,Info*,s32);
s32 cpk_rebase_entry_info(Obj*,Info*,Info*) __attribute__((noinline));
s32 cpk_rebase_entry_info(Obj*a,Info*b,Info*c){s32 r=1;if(b){c->a=b->a;c->b=b->b;c->d=b->d;c->c=b->c;c->off=b->off+a->off;c->e=b->e;c->f=b->f;c->g=b->g;}else{c->g=0;r=0;c->off=0;c->a=0;c->b=0;c->d=0;c->c=0;c->e=0;c->f=0;}return r;}
void cpk_lookup_row_info(Obj*a,Info*b,s32 c){Info tmp;Info*p;if(!cpk_has_ready_toc() || (p=&tmp,!cpk_toc_read_entry((u8*)a+0xB8,&tmp,c)))p=0;cpk_rebase_entry_info(a,p,b);}
