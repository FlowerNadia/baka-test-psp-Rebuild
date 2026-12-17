extern char D_08949BA0[],D_08949BF0[],D_08949C00[],D_08949C10[],adxt_handle_pool[];
extern char *D_08ADA740;
extern s32 adxt_init_refcount,adxt_group5_server_id,adxt_force_center_pan,adxt_group4_server_id,adxt_tick_count;
extern void crw_set_version_pointer(void),adx_acquire_runtime_ref(void),adx_lock_type_1(void),sjuni_init(void),sjrbf_init(void),sjmem_init(void),adx_error_init(void),adxstmf_init(void),adxsjd_init(void),adxf_init(void),adx_output_init(void),lsc_init(void),svm_init(void),adx_unlock_type_1(void);
extern void adxt_output_error_callback(void),adxt_lsc_error_callback(void),adxt_group2_server(void),adxt_group4_stream_server(void),adxt_group5_lsc_server(void);
extern void adx_output_set_error_callback_noop(void(*)(void),s32),lsc_set_error_callback(void(*)(void),s32),memset(void*,s32,s32),svm_set_named_server_slot(s32,s32,void(*)(void),s32,char*),adxt_set_default_server_frequency(s32);
extern s32 svm_register_named_server(s32,void(*)(void),s32,char*);
void adxt_init(void){
 D_08ADA740=D_08949BA0;crw_set_version_pointer();
 if(adxt_init_refcount==0){
 adx_acquire_runtime_ref();adx_lock_type_1();sjuni_init();sjrbf_init();sjmem_init();adx_error_init();adxstmf_init();adxsjd_init();adxf_init();adx_output_init();lsc_init();svm_init();
 adx_output_set_error_callback_noop(adxt_output_error_callback,0);lsc_set_error_callback(adxt_lsc_error_callback,0);
 memset(adxt_handle_pool,0,0xC40);
 svm_set_named_server_slot(2,1,adxt_group2_server,0,D_08949BF0);
 adxt_group4_server_id=svm_register_named_server(4,adxt_group4_stream_server,0,D_08949C00);
 adxt_group5_server_id=svm_register_named_server(5,adxt_group5_lsc_server,0,D_08949C10);
 adxt_tick_count=0;adxt_force_center_pan=0;
 adxt_set_default_server_frequency(60);adx_unlock_type_1();
 }
 adxt_init_refcount++;
}