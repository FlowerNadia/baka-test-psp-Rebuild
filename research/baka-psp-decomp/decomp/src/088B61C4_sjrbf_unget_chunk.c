typedef struct {s32 unk0,valid,unk8,sizeC,size10,pos14,pos18;char*base;s32 size,extra24,count28,pad2C,count30,pad34;void(*callback)(s32,s32);s32 context;} Obj;
typedef struct{char*data;s32 count;} Buf;
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
extern char D_0894C684[],D_0894C63C[],D_0894C690[],D_0894C69C[],D_0894C4B4[],D_0894C4D4[];
static inline void error(char*b,char*t,char*m){crw_strcpy_ignoring_capacity(b,64,t);crw_strcat_ignoring_capacity(b,64,m);sj_report_error(b);}
void sjrbf_unget_chunk(Obj*p,s32 mode,Buf*out){char nullmsg[64],invalidmsg[64],sizemsg[64];s32 pos;
if(!p){error(nullmsg,D_0894C69C,D_0894C4D4);return;}
if(!p->valid){error(invalidmsg,D_0894C690,D_0894C4B4);return;}
if(!p->size){error(sizemsg,D_0894C684,D_0894C63C);return;}
if(out->count<=0||!out->data)return;
if(mode==0){pos=(p->pos14+p->size-out->count)%p->size;if(pos==(out->data-p->base)%p->size){p->pos14=pos;p->size10+=out->count;}else if(p->callback)p->callback(p->context,-3);p->count28-=out->count;}
else if(mode==1){pos=(p->pos18+p->size-out->count)%p->size;if(pos==(out->data-p->base)%p->size){p->pos18=pos;p->sizeC+=out->count;}else if(p->callback)p->callback(p->context,-3);p->count30-=out->count;}
else{out->count=0;out->data=0;if(p->callback)p->callback(p->context,-3);}
}