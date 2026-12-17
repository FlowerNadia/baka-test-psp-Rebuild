typedef struct{u8 pad[8];u32 buffer;u8 p2[32];s32 error;u8 p3[0x834];u8 id,screen,mode,flag,p868,state;u8 p4[6];u8 a870;s8 a871,a872;u8 a873,p874,a875,a876,p877;}G;
typedef struct{u8 p[16];s8 a,b;u8 c,d;}Other;
extern u8 D_00072800[];
extern G savedata_work;extern Other game_runtime_flags;
extern void sound_play_rotating_effect(s32);extern void save_pack_selected_slot(s32);extern void save_refresh_slot_cache(u8);extern void save_menu_page_refresh_noop(s32);
extern s32 save_menu_between_writes_stub(void);extern s32 savedata_write_named_file_tick(s32,s32,u32,u32);extern s32 savedata_list_files_tick(u8);extern s32 savedata_check_files_and_space_tick(u8);
void save_menu_write_slot_tick(void){s32 r,state=savedata_work.state;
switch(state){
case 0:savedata_work.state++;
case 1:switch(savedata_list_files_tick(savedata_work.id)){
case 2:savedata_work.flag=1;
case 3:savedata_work.state++;break;
case -1:savedata_work.state=98;break;
case -99:savedata_work.state=99;break;
}break;
case 2:switch(savedata_check_files_and_space_tick(savedata_work.id)){
case -3:case 1:save_pack_selected_slot(1);savedata_work.state++;break;
case -5:savedata_work.a875=255;savedata_work.screen=13;savedata_work.mode=5;savedata_work.error=100;
case -4:case -2:case -1:case 0:break;
case -99:savedata_work.state=99;break;
}break;
case 3:r=savedata_write_named_file_tick(2,0,savedata_work.buffer,0x2000);if(r==1)savedata_work.state++;else if(r==-5)savedata_work.state=97;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;break;
case 4:r=save_menu_between_writes_stub();if(r==1)savedata_work.state++;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;break;
case 5:r=savedata_write_named_file_tick(3,1,savedata_work.buffer+0x2000,(u32)D_00072800);if(r==1){game_runtime_flags.d=savedata_work.a870;game_runtime_flags.a=savedata_work.a871;game_runtime_flags.b=savedata_work.a872;sound_play_rotating_effect(0);
savedata_work.a876=1;savedata_work.flag=0;savedata_work.state=0;savedata_work.a875=10;savedata_work.screen=11;save_refresh_slot_cache(savedata_work.a873);save_menu_page_refresh_noop(0);}else if(r==-5)savedata_work.state=97;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;break;
case 97:case 98:case 99:if(state==97)savedata_work.error=100;else if(state==98)savedata_work.error=104;
savedata_work.state=0;savedata_work.screen=13;savedata_work.mode=1;savedata_work.a875=255;
break;default:savedata_work.state=0;break;}
}