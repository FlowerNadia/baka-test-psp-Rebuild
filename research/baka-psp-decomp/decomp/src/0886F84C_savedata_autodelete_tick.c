typedef struct {u8 pad0[0x1c];s32 result;u8 pad20[0x10];s32 mode;u8 pad34[0x598];s32 detail;u8 pad5D0[0x20];s32 extra;u8 pad5F4[12];} SaveParam;
typedef struct {u8 pad[16];SaveParam param;u8 pad610[0x224];s32 busy;u8 x,state;} SaveState;
extern SaveState savedata_work;
extern void memset(void*,s32,s32);
extern void psp_utility_init_header(void*,s32);
extern void savedata_set_game_and_slot_ids(s32);
extern void savedata_start(void);
extern s32 sceUtilitySavedataGetStatus(void);
static inline s32 detail_result(SaveParam*p){s32 v=p->detail;return v==1?-1:v==0?1:-99;}
s32 savedata_autodelete_tick(s32 arg){
SaveParam *p=&savedata_work.param;
switch(savedata_work.state){
case 0:
memset(p,0,0x600);psp_utility_init_header(p,0x600);
p->mode=9;p->extra=0;
savedata_set_game_and_slot_ids(arg);savedata_start();
savedata_work.state++;
break;
case 1:
if((sceUtilitySavedataGetStatus()|savedata_work.busy)==0){
s32 result;
switch(p->result){
case 0:result=1;break;
case 2:
result=detail_result(p);
break;
default:result=p->result<0?-99:-1;break;
}
savedata_work.state=0;return result;
}break;
default:savedata_work.state=0;break;
}return 0;
}