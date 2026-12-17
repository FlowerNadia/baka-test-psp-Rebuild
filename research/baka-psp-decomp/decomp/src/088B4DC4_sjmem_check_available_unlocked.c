typedef struct {s32 unk0,valid,unk8,available,pad10,pad14,pad18; void (*callback)(s32,s32);s32 context;} Obj4;
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
extern char D_0894C314[],D_0894C334[],D_0894C428[],D_0894C434[];
static inline void error4(char *buffer,char *tag,char *text){crw_strcpy_ignoring_capacity(buffer,64,tag);crw_strcat_ignoring_capacity(buffer,64,text);sj_report_error(buffer);}
s32 sjmem_check_available_unlocked(Obj4 *p,s32 mode,s32 requested,s32 *done){
char nullmsg[64];char invalidmsg[64];s32 n;
if(!p){error4(nullmsg,D_0894C434,D_0894C334);return 0;}
if(!p->valid){error4(invalidmsg,D_0894C428,D_0894C314);return 0;}
n=0;
if(mode!=0){if(mode==1)n=p->available<requested?p->available:requested;else if(p->callback)p->callback(p->context,-3);}
*done=n;return n==requested;
}