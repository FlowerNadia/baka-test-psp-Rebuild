typedef struct {s32 a[16];void*handle;u8 work[0x60];s32 refs,init,x[5];} S;
extern s32 acssvr_is_initialized(S*);
extern void adxt_init(void),aixp_init(void),acssvr_server_callback(void);
extern void svm_set_named_server_slot(s32,s32,void(*)(void),void*,char*);
extern void *ACSVHL_Create(void*,s32);
extern s32 ACSVHL_Init(void*);
extern void acsvhl_set_first_word(void*),acs_report_error(char*,void*),ACSSVR_Finish(void*);
extern char D_0894D420[],D_0894D430[];
s32 ACSSVR_Init(S*p){
if(acssvr_is_initialized(p)||p->init)goto ready;
p->init=1;
p->a[0]=0;p->a[1]=0;p->a[2]=0;p->a[3]=0;p->a[4]=0;p->a[5]=0;p->a[6]=0;p->a[7]=0;
p->a[8]=0;p->a[9]=0;p->a[10]=0;p->a[11]=0;p->a[12]=0;p->a[13]=0;p->a[14]=0;p->a[15]=0;
p->refs=0;p->x[0]=0;p->x[1]=0;p->x[2]=0;p->x[3]=0;p->x[4]=0;
adxt_init();aixp_init();
svm_set_named_server_slot(2,4,acssvr_server_callback,p,D_0894D420);
p->handle=ACSVHL_Create(p->work,96);
{s32 status=ACSVHL_Init(p->handle);void*arg=p;char*msg=D_0894D430;if(status==0){acs_report_error(msg,arg);ACSSVR_Finish(p);return 0;}
acsvhl_set_first_word(p->handle);p->init=0;}
ready:p->refs++;return 1;
}
