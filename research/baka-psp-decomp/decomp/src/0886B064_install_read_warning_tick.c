extern s32 get_install_read_warning(void);
extern void clear_install_read_warning(void),psp_msg_dialog_init_params(s32),psp_msg_dialog_set_options(s32),psp_msg_dialog_set_text(void*),psp_msg_dialog_start(void);
extern s32 install_bind_manifest_tick(s32),psp_msg_dialog_poll(void);
extern void *install_read_warning_texts[3];
extern u8 install_read_warning_phase;
s32 install_read_warning_tick(void) {
s32 n;u8 v;
switch(install_read_warning_phase) {
case 0:n=get_install_read_warning();v=90;if(n)v=install_read_warning_phase+1;install_read_warning_phase=v;break;
case 1:n=get_install_read_warning();psp_msg_dialog_init_params(1);psp_msg_dialog_set_options(0);psp_msg_dialog_set_text(install_read_warning_texts[n-1]);psp_msg_dialog_start();install_read_warning_phase++;break;
case 2:if(psp_msg_dialog_poll()==1){clear_install_read_warning();install_read_warning_phase=90;}break;
case 3:if(install_bind_manifest_tick(0)==1)install_read_warning_phase++;break;
default:install_read_warning_phase=0;return 1;
}
return 0;
}