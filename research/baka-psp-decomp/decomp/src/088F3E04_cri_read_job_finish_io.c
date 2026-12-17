typedef struct Obj3E {void *handle;s32 value,unk8,state,unk10,status,unk18,unk1c,cbarg;u8 pad24[32];s32 value44,value48;u8 pad4c[8];s8 flag54;s8 flag55,flag56,flag57,flag58,flag59,flag5a,flag5b;void (*cb)(s32,struct Obj3E*,s32,s32,s32,s32,s32);s32 userdata;} Obj3E;
typedef struct {u8 pad[0x54]; s32 flag54 : 8;} Bits;
extern s32 cri_read_job_io_suspended; extern void cri_io_close(void*,s32);
s32 cri_read_job_finish_io(Obj3E *p){
if(p->flag56 || (p->flag5a && ((Bits*)p)->flag54)){
if(cri_read_job_io_suspended)goto done;
if(p->cb)p->cb(p->userdata,p,5,p->cbarg,0,0,0);
cri_io_close(p->handle,p->value);
if(p->cb)p->cb(p->userdata,p,6,p->cbarg,0,0,0);
p->value=0;p->flag5a=0;
}
if(p->flag54){p->state=7;p->status=3;}
else if(p->flag58){p->state=4;}
else if(p->flag59)p->state=5;
else {p->state=6;p->value48=p->value44;}
done: return 0;}