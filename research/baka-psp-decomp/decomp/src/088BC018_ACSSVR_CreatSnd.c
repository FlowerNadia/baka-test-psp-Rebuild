extern int acssvr_is_initialized(void**);extern int ACSSND_Init(void*,int,void*,int);extern void *ACSSND_Create(void*,int);extern void acssvr_destroy_sound(void**,void*);extern void acs_report_error(char*);extern char D_0894D314[],D_0894D350[],D_0894D388[];
static inline int call_99AC(f32 a1,void*a2,int a3,void*a0){union{f32 f;s32 i;}v;v.f=a1;return ACSSND_Init(a0,v.i,a2,a3);}
void *ACSSVR_CreatSnd(void**slots,int arg1,void*mem,int size){
union{u64 wide;struct{void**slots;char*mem;}v;}sm;
void*snd=0;int i=0;void**p;sm.v.slots=slots;sm.v.mem=(char*)mem;
if(!acssvr_is_initialized(sm.v.slots)){acs_report_error(D_0894D388);return 0;}goto scan;
found:snd=ACSSND_Create(sm.v.mem,size);sm.v.mem+=228;size-=228;*p=snd;goto searched;
scan:{u32 q=(u32)sm.v.slots;void**cursor=sm.v.slots;do{
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
p=cursor++;if(!*(void**)q)goto found;i++;q+=4;
}while(i<16);goto searched;searched:;}
if(i==16){acs_report_error(D_0894D314);goto fail;}
union{f32 f;s32 i;} ai;ai.i=arg1;if(!call_99AC(ai.f,sm.v.mem,size,snd)){acs_report_error(D_0894D350);goto fail;}return snd;
fail:acssvr_destroy_sound(sm.v.slots,snd);return 0;}