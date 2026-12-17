typedef struct{void*items[16];void*handle;u8 pad[0xA4-0x44];s32 count,state,param;} S;
extern char D_0894D2DC[];
extern void acssvr_destroy_sound(S*,void*);
extern void SVM_DelCbSvr(s32,s32);
extern void aixp_finish(void);
extern void ADXT_Finish(void);
extern void acsvhl_finish(void*);
extern void acsvhl_reset_fields(void*);
extern void acs_report_error(char*);
void ACSSVR_Finish(S*p){s32 i;void**q;
if(p->state==0)p->count--;
if(p->count<0){acs_report_error(D_0894D2DC);return;}
if(p->count==0||p->state==1){i=0;q=p->items;loop7: {acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);acssvr_destroy_sound(p,*q++);i+=8;if(i<16)goto loop7;}
if(p->handle){acsvhl_finish(p->handle);acsvhl_reset_fields(p->handle);p->handle=0;}
SVM_DelCbSvr(2,4);SVM_DelCbSvr(5,p->param);aixp_finish();ADXT_Finish();p->state=0;}}