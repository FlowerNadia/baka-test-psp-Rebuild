extern s32 save_menu_poll_input(void);extern void sound_play_rotating_effect(s32);
extern struct {u8 pad[0x864];u8 mode,state,substate;u8 pad2[10];s8 row,col;u8 selected,pad3,next;} savedata_work;
extern struct {u8 pad[0x15];u8 flag;}game_runtime_flags;
extern struct {u8 pad[0x3c];u16 status;u8 tail[0x50-0x3e];}save_slot_cache[];
void save_menu_handle_slot_input(void){
 u16 result=save_menu_poll_input()&255;u16 status;u8 mode;
 if(result==1){
 savedata_work.selected=savedata_work.col+savedata_work.row;
 mode=savedata_work.mode;status=save_slot_cache[savedata_work.selected].status;
 if(mode==0){
 if(status){savedata_work.next=9;savedata_work.state=9;}
 else {savedata_work.next=7;savedata_work.state=10;}
 sound_play_rotating_effect(0);return;
 }
 if(status==1){savedata_work.next=12;savedata_work.state=6;sound_play_rotating_effect(0);return;}
 sound_play_rotating_effect(3);return;
 }else if(result==255){
 sound_play_rotating_effect(1);
 if(game_runtime_flags.flag){savedata_work.next=26;savedata_work.state=14;savedata_work.substate=5;}else{
 savedata_work.next=255;savedata_work.state=18;}
 }
}