typedef struct Link{struct Link*next;}Link;
typedef struct{u8 pad[4];s8 valid;u8 rest[19];Link*lists[1];} Handle;
extern char D_0894C6F4[],D_0894C714[],D_0894C778[],D_0894C784[];
extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
static s32 count_links(Link*q){s32 n=0;while(q){q=q->next;n++;}return n;}
static void report(char*b,const char*code,const char*reason){crw_strcpy_ignoring_capacity(b,64,code);crw_strcat_ignoring_capacity(b,64,reason);sj_report_error(b);}
s32 sjuni_count_chunks(Handle*h,s32 i){s32 n;sj_lock();if(!h){char buf[64];report(buf,D_0894C778,D_0894C714);n=0;}else if(!h->valid){char buf[64];report(buf,D_0894C784,D_0894C6F4);n=0;}else{n=count_links(*(Link **)((u32)h+(i<<2)+24));}sj_unlock();return n;}