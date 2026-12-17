typedef struct {s32 unk0,valid,unk8,sizeC,size10,pos14,pos18,pad1C,pos20,extra24,pad28,pad2C,pad30,pad34;void (*callback)(s32,s32);s32 context;} Obj;
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
extern char D_0894C6A8[],D_0894C6B4[],D_0894C4B4[],D_0894C4D4[];
static inline void error(char*b,char*t,char*m){crw_strcpy_ignoring_capacity(b,64,t);crw_strcat_ignoring_capacity(b,64,m);sj_report_error(b);}
s32 sjrbf_check_chunk(Obj*p,s32 mode,s32 requested,s32*done){
char nullmsg[64],invalidmsg[64];s32 n,avail;
if(!p){error(nullmsg,D_0894C6B4,D_0894C4D4);return 0;}
if(!p->valid){error(invalidmsg,D_0894C6A8,D_0894C4B4);return 0;}
if(mode==0){avail=p->pos20-p->pos14+p->extra24;avail=p->size10<avail?p->size10:avail;n=avail<requested?avail:requested;}
else if(mode==1){avail=p->pos20-p->pos18+p->extra24;avail=p->sizeC<avail?p->sizeC:avail;n=avail<requested?avail:requested;}
else {n=0;if(p->callback)p->callback(p->context,-3);}
*done=n;return n==requested;
}