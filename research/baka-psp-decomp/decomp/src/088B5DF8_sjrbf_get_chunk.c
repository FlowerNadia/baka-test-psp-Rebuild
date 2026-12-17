typedef struct {s32 unk0,valid,unk8,sizeC,size10,pos14,pos18;char*base;s32 size,extra24,count28,pad2C,count30,pad34;void(*callback)(s32,s32);s32 context;} Obj;
typedef struct{char*data;s32 count;} Buf;
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
extern char D_0894C630[],D_0894C63C[],D_0894C654[],D_0894C660[],D_0894C4B4[],D_0894C4D4[];
static inline void error(char*b,char*t,char*m){crw_strcpy_ignoring_capacity(b,64,t);crw_strcat_ignoring_capacity(b,64,m);sj_report_error(b);}
void sjrbf_get_chunk(Obj*p,s32 mode,s32 requested,Buf*out){char nullmsg[64],invalidmsg[64],sizemsg[64];s32 n,avail;
if(!p){error(nullmsg,D_0894C660,D_0894C4D4);return;}
if(!p->valid){error(invalidmsg,D_0894C654,D_0894C4B4);return;}
if(!p->size){error(sizemsg,D_0894C630,D_0894C63C);return;}
if(mode==0){avail=p->size-p->pos14+p->extra24;avail=p->size10<avail?p->size10:avail;n=avail<requested?avail:requested;out->count=n;out->data=p->base+p->pos14;p->pos14=(p->pos14+out->count)%p->size;p->size10-=out->count;p->count28+=out->count;}
else if(mode==1){avail=p->size-p->pos18+p->extra24;avail=p->sizeC<avail?p->sizeC:avail;n=avail<requested?avail:requested;out->count=n;out->data=p->base+p->pos18;p->pos18=(p->pos18+out->count)%p->size;p->sizeC-=out->count;p->count30+=out->count;}
else{out->count=0;out->data=0;if(p->callback)p->callback(p->context,-3);}}
