typedef struct{s8 state;u8 pad[195];} Entry41;
extern Entry41 adxt_handle_pool[16];extern volatile s32 adxt_server_phase;
extern void(*adxt_before_server_callback)(void*),(*adxt_after_server_callback)(void*),(*adxt_before_output_callback)(void*),(*adxt_after_output_callback)(void*);
extern void *adxt_before_server_user,*adxt_after_server_user,*adxt_before_output_user,*adxt_after_output_user;
void adx_lock_type_1(void);void adx_unlock_type_1(void);void adxsjd_service_all(void);void adx_output_service_all(void);void adxt_ExecHndl(Entry41*);
static __inline__ void update41(Entry41*p){if(p->state==1)adxt_ExecHndl(p);}
void adxt_run_server_cycle(void){Entry41*p;s32 i;
adx_lock_type_1();if(adxt_server_phase){adx_unlock_type_1();return;}adxt_server_phase=1;adx_unlock_type_1();
if(adxt_before_server_callback)adxt_before_server_callback(adxt_before_server_user);
adxsjd_service_all();adxt_server_phase=2;
for(i=0;i<16;i++){p=&adxt_handle_pool[i];update41(p);}
adxt_server_phase=3;if(adxt_before_output_callback)adxt_before_output_callback(adxt_before_output_user);
adx_output_service_all();if(adxt_after_output_callback)adxt_after_output_callback(adxt_after_output_user);
adxt_server_phase=0;if(adxt_after_server_callback)adxt_after_server_callback(adxt_after_server_user);
}