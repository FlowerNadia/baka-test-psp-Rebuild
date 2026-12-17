extern void (*D_0893C00C[])(s32,s32,s32);
extern s32 (*fade_api[])(s32);
extern u8 *install_menu_work_ptr;
void board_sidebar_step(s32 a,u8 b){if(b){D_0893C00C[18](a,7,100);return;}D_0893C00C[19](a,7,0);}
void board_info_panel_step_alpha_by(s32 a,u8 b,s16 c){s32 n=a+6;if(b){D_0893C00C[18](n,c,255);return;}D_0893C00C[19](n,c,0);}
void board_info_panel_step_alpha(s32 a,u8 b){s32 n=a+6;if(b){D_0893C00C[18](n,24,255);return;}D_0893C00C[19](n,24,0);}
void install_menu_wait_fade(void){if(fade_api[8](8)){install_menu_work_ptr[4]=2;install_menu_work_ptr[5]=1;install_menu_work_ptr[6]=255;}}