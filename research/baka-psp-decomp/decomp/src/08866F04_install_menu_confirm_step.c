typedef struct {u8 p[4];u8 state,mode,message,pad,active,phase;} UI6;
extern UI6 *install_menu_work_ptr;
extern void install_menu_init_hook_noop(void);
extern s32 sprite_dialog_poll(void);
void install_menu_confirm_step(void){switch((s32)install_menu_work_ptr->phase){
case 99:install_menu_work_ptr->state=4;install_menu_work_ptr->mode=2;install_menu_work_ptr->message=255;install_menu_work_ptr->phase=0;install_menu_init_hook_noop();break;
case 0:if(install_menu_work_ptr->active){install_menu_work_ptr->phase=99;}else{install_menu_work_ptr->message=35;install_menu_work_ptr->phase++;}break;
case 1:{s32 r=sprite_dialog_poll();if(r==1)install_menu_work_ptr->phase=99;else if(r==2){install_menu_work_ptr->state=5;install_menu_work_ptr->message=255;install_menu_work_ptr->phase=0;}}break;
default:install_menu_work_ptr->phase=0;break;
}}