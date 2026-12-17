typedef struct {s32 x;u8 state,ready,code;} State;
extern State *install_menu_work_ptr;
extern struct {u8 pad[44];s32 status;} savedata_work;
extern s32 savedata_message_tick(s32);
extern s32 psp_msg_dialog_get_result(void),psp_msg_dialog_get_button(void);
void install_handle_savedata_message(void){
 s32 result;
 u8 code=install_menu_work_ptr->code;
 if(code!=255)result=savedata_message_tick(code);
 else result=savedata_message_tick(savedata_work.status);
 if(result){
 install_menu_work_ptr->state=2;install_menu_work_ptr->ready=1;
 code=install_menu_work_ptr->code;
 if(code==107 || code==108){
 result=psp_msg_dialog_get_result();
 install_menu_work_ptr->code=6;
 if(result==0){
 if(psp_msg_dialog_get_button()==1){install_menu_work_ptr->state=5;install_menu_work_ptr->code=255;}
 }
 }else{
 if(savedata_work.status==(s32)0x80110321){install_menu_work_ptr->state=8;install_menu_work_ptr->code=107;}
 else install_menu_work_ptr->code=6;
 }
 }
}