typedef struct {u8 pad[0x2c];s32 result;u8 pad2[0x83d-0x30];u8 changed;u8 pad3[0x864-0x83e];u8 mode,state,substate,flag;u8 pad4[0x875-0x868];u8 next;} SaveMenu;
extern SaveMenu savedata_work;
extern s32 savedata_check_files_and_space_tick(u8);
void save_menu_check_space_tick(void){
 switch(savedata_check_files_and_space_tick(savedata_work.mode)){
 case -3:case 1:
 if(savedata_work.flag){savedata_work.next=255;savedata_work.state=5;savedata_work.changed=1;}
 else{savedata_work.next=6;savedata_work.state=4;}break;
 case -2:
 if(savedata_work.mode==0){savedata_work.next=255;savedata_work.state=5;}
 else{savedata_work.next=255;savedata_work.state=13;savedata_work.substate=15;savedata_work.result=102;}break;
 case -4:
 if(savedata_work.mode==0){savedata_work.next=255;savedata_work.state=5;}
 else{savedata_work.next=15;savedata_work.state=17;savedata_work.substate=15;}break;
 case -5:
 if(savedata_work.mode==0){savedata_work.next=255;savedata_work.state=13;savedata_work.substate=15;savedata_work.result=100;}
 else{savedata_work.next=6;savedata_work.state=4;}break;
 case -99:savedata_work.next=255;savedata_work.state=13;savedata_work.substate=15;break;
 }
}