typedef struct {u8 pad[0x30];s32 type;} BufferEE;
typedef struct {u8 pad[0x10];BufferEE buffer;u8 pad2[0x7F0];s32 busy;u8 unknown,state;s16 fade;} DataEE;
extern DataEE savedata_work;
extern void (*fade_api[])(s16);
extern void savedata_start(void),savedata_set_game_and_slot_ids(s32),psp_utility_init_header(BufferEE*,s32),memset(BufferEE*,s32,s32);
extern s32 sceUtilitySavedataGetStatus(void);
s32 savedata_delete_utility_tick(void){
 BufferEE *buffer=&savedata_work.buffer;
 switch(savedata_work.state){
 case 0:{
 s32 fade=savedata_work.fade-16;
 savedata_work.fade=fade;
 if((s16)fade < -127){savedata_work.fade=-128;savedata_work.state++;}
 fade_api[4](savedata_work.fade);}break;
 case 1:
 memset(buffer,0,0x600);
 psp_utility_init_header(buffer,0x600);
 buffer->type=7;
 savedata_set_game_and_slot_ids(3);savedata_start();savedata_work.state++;break;
 case 2:
 if((sceUtilitySavedataGetStatus()|savedata_work.busy)==0)savedata_work.state++;
 break;
 case 3:{
 s32 fade=savedata_work.fade+16;
 savedata_work.fade=fade;
 if((s16)fade<0){fade_api[4](savedata_work.fade);}
 else{savedata_work.fade=0;savedata_work.state=0;fade_api[4](0);return 1;}
 }break;
 default:savedata_work.state=0;break;
 }return 0;
}