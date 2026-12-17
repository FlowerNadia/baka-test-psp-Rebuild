typedef struct Link {struct Link*next;} Link;
typedef struct {s32 unk;s8 valid;u8 pad[15];Link*head;} Pool;
extern char D_0894C790[],D_0894C79C[],D_0894C6F4[],D_0894C714[];
extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
static s32 count_links(Link*q){s32 n=0;while(q){q=q->next;n++;}return n;}
static void report(char*b,const char*code,const char*reason){crw_strcpy_ignoring_capacity(b,64,code);crw_strcat_ignoring_capacity(b,64,reason);sj_report_error(b);}
s32 sjuni_count_free_nodes(Pool*p){char nullmsg[64];char badmsg[64];s32 n;sj_lock();if(!p){report(nullmsg,D_0894C790,D_0894C714);n=0;}else if(!p->valid){report(badmsg,D_0894C79C,D_0894C6F4);n=0;}else{n=count_links(p->head);}sj_unlock();return n;}