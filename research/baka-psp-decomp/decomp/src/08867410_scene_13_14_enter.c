extern s32(*scene_api[22])(void);
extern void*(*game_heap_api[10])(s32,s32);
typedef struct{void*data;s8 mode,zero;u8 alpha;u8 pad[5];} State674;
extern State674*install_menu_work_ptr;
extern void memset(void*,s32,s32),install_menu_alloc_aux(void),savedata_reset_utility(void),asset_reset_load_steps(void);
extern s32 asset_group6_member_alloc_size(s32);
void scene_13_14_enter(void){s8 n;scene_api[7]();install_menu_work_ptr=game_heap_api[1](12,1);memset(install_menu_work_ptr,0,12);n=9;if(scene_api[18]()==13)n=0;install_menu_work_ptr->mode=n;install_menu_work_ptr->zero=0;install_menu_work_ptr->alpha=255;install_menu_work_ptr->data=game_heap_api[1](asset_group6_member_alloc_size(8),1);install_menu_alloc_aux();savedata_reset_utility();asset_reset_load_steps();}