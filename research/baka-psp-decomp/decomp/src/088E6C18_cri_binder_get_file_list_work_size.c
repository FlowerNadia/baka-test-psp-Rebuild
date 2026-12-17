/* identical to scene_17_enter (matched), with its names changed by decompdecomp */
extern void cri_binder_calc_file_list_work_size(void);
extern void scenario_set_launch_parameters(s32,s32,s32,s32);
extern void scenario_start_with_record(s32,s32,s32);
extern u8 system_save_live[];
extern u8 boot_sequence_state[4];
extern void (*fade_api[16])(void);
void cri_binder_get_file_list_work_size(void) { cri_binder_calc_file_list_work_size(); }
s32 system_flags_all_nine_set(void) { s32 i; for(i=0;i<9;i++) { if(!system_save_live[0x15D8+i]) return 0; } return 1; }
void scene17_start_scenario(s32 a) { scenario_set_launch_parameters(a&0xFFFF,255,255,255); scenario_start_with_record(17,0,0); }
void boot_scene_leave(void) { boot_sequence_state[0]=0; boot_sequence_state[1]=0; boot_sequence_state[3]=0; fade_api[14](); }