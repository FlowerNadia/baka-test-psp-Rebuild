extern struct State {char pad[0x5c];u8 state;char gap[4];u8 result;char rest[22];}system_menu_work;
extern int system_menu_fade_in_step(void),system_menu_poll_input(void),system_menu_fade_out_step(void);
int confirm_dialog_result(void){switch(system_menu_work.state){
case 0:if(system_menu_fade_in_step())system_menu_work.state++;break;
case 1:system_menu_work.result=system_menu_poll_input();if(system_menu_work.result==2)system_menu_work.state=2;else if(system_menu_work.result==1)system_menu_work.state=3;break;
case 2:if(system_menu_fade_out_step()){system_menu_work.state=0;return 2;}break;
case 3:system_menu_work.state=0;return 1;
}return 0;}