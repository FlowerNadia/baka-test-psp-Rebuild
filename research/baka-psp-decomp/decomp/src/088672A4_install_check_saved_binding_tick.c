/* Hypothesis: creating comparison operands through a compound literal changes equality canonicalization, giving bne v0,a0. */
extern u8 *install_menu_work_ptr;
extern u8 game_runtime_flags[], system_save_live[];
extern void (*scene_api[])(s32);
s32 asset_verify_listed_file(void); s32 install_bind_manifest(s32); s32 install_check_active_binding(s32);
void install_check_saved_binding_tick(void) {
u8 v;
switch(install_menu_work_ptr[9]) {
case 0:install_menu_work_ptr[9]=90;game_runtime_flags[0x49]=0;
if(system_save_live[0x15fc] && asset_verify_listed_file()==1) install_menu_work_ptr[9]=1;
break;
case 1:game_runtime_flags[0x49]=1;v=90;
if(install_check_active_binding(1)==0) v=install_menu_work_ptr[9]+1;
install_menu_work_ptr[9]=v;game_runtime_flags[0x49]=0;break;
case 2:{struct {s32 r,one;} c={install_bind_manifest(1),1};
if(c.r==c.one) {system_save_live[0x15fc]=1; v=install_menu_work_ptr[9];}
else {install_bind_manifest(0); system_save_live[0x15fc]=0; v=install_menu_work_ptr[9];}
install_menu_work_ptr[9]=v+1;}break;
default:game_runtime_flags[0x49]=1; install_menu_work_ptr[9]=0; scene_api[5](1); break;
}}