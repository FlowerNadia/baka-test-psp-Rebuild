typedef struct {u8 pad[0x2c];s32 result;u8 pad2[0x5dc-0x30];s32 inner;u8 pad3[0x834-0x5e0];s32 busy;u8 pad4[1];u8 state;} SaveState;
extern SaveState savedata_work;
extern void savedata_prepare_file_list(s32,s32),savedata_start(void);
extern s32 sceUtilitySavedataGetStatus(void);
s32 savedata_list_files_tick(s32 arg){
 s32 r;
 switch(savedata_work.state){
 case 0:savedata_prepare_file_list(1,arg);savedata_start();savedata_work.state++;break;
 case 1:if((sceUtilitySavedataGetStatus()|savedata_work.busy)==0){
 switch(savedata_work.result){
 case (s32)0x80110327:r=2;break;
 case 2:switch(savedata_work.inner){
 case (s32)0x80110327:r=2;break;
 case 0:r=3;break;
 case 1:r=-1;break;
 default:r=-99;break;
 }break;
 default:r=savedata_work.result<0?-99:3;break;
 }
 savedata_work.state=0;return r;
 }break;
 default:savedata_work.state=0;break;
 }return 0;
}