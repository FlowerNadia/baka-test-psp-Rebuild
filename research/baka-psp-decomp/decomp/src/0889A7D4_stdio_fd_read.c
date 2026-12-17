void adx_enter_noop(void);void adx_leave_noop(void);
s32 lsc_enqueue_file_range(s32,char*,s32,s32,s32);void adx_report_error(char*);void adx_report_error_pair(char*,char*);extern char D_08949C9C[],D_08949CCC[];
void adxt_enqueue_file(void *p,char *name) {s32 id;adx_enter_noop();id=*(s32*)((u8*)p+0x94);if(!p)adx_report_error(D_08949C9C);else if(lsc_enqueue_file_range(id,name,0,0,0xFFFFF)<0)adx_report_error_pair(D_08949CCC,name);adx_leave_noop();}
typedef struct Audio {u8 pad[12];s16 flags,id;u8 pad10[0x40];s32 pos;void *handle;} Audio;
void libc_lseek_reentrant(void*,s16,s32,s32);void libc_write_reentrant(void*,s16,s32,s32);s32 libc_read_reentrant(void*,s16,s32,s32);
void stdio_fd_write(Audio*p,s32 a,s32 b) {if(p->flags&0x100)libc_lseek_reentrant(p->handle,p->id,0,2);p->flags&=~0x1000;libc_write_reentrant(p->handle,p->id,a,b);}
s32 stdio_fd_read(Audio*p,s32 a,s32 b) {s32 n=libc_read_reentrant(p->handle,p->id,a,b);if(n>=0)p->pos+=n;else p->flags&=~0x1000;return n;}
typedef struct Node {struct Node *next;s32 count;Audio *items;} Node;
s32 stdio_walk_streams(s32 p,s32(*cb)(Audio*)) {s32 i; s32 result; Audio *a; Node *n; result=0;n=(Node*)(p+0x1D8);if(n){do{i=n->count-1;a=n->items;if(i>=0){do{if(a->flags)result|=cb(a);i--;a++;}while(i>=0);}n=n->next;}while(n);}return result;}
