typedef struct {u8 pad[0x2c];s32 status;u8 pad2[0x864-0x30];u8 mode,state,next;u8 pad3[0x875-0x867];u8 message;} S680;
extern S680 savedata_work;
extern s32 savedata_message_tick(s32);extern s32 psp_msg_dialog_get_result(void);extern s32 psp_msg_dialog_get_button(void);
void save_menu_handle_error_dialog(void){S680*p=&savedata_work;if(savedata_message_tick(p->status)){
p->state=p->next;
switch(p->status){
case 100:if(psp_msg_dialog_get_result()==0&&psp_msg_dialog_get_button()==1)p->state=12;break;
case (s32)0x80110321:case (s32)0x80110322:case (s32)0x80110325:
{ s8 m=22;if(p->mode==1)m=21;p->message=m;p->state=14;p->next=1;}break;

}
}}