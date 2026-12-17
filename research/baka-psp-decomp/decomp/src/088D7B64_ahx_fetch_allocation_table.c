extern s32 ahx_allocation_table;
extern char D_0894FE98[],D_0894FEC4[];
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern void adxt_stop_player(void*),adxt_start_decoder_sj(void*,void*),adxt_set_zero_skip(void*,s32),adxt_service_players(void),adxt_StartMemIdx(void*,void*,s32);
extern void *sjmem_create(void*,s32),*adxt_get_output_handle(void*);
extern s32 adx_output_status_zero_stub(void*),adxt_GetStat(void*);
s32 ahx_fetch_allocation_table(s32 a,s32*out){*out=ahx_allocation_table;return 30;}
void adxt_start_memory(char*p,void*q){void*r;adx_enter_noop();if((p==0)|(q==0)){adx_report_error(D_0894FE98);}else{adxt_stop_player(p);adx_lock_type_1();r=sjmem_create(q,0x40000000);if(r){p[2]=2;adxt_start_decoder_sj(p,r);adxt_set_zero_skip(p,0);adx_unlock_type_1();}else{adx_unlock_type_1();adx_report_error(D_0894FEC4);}}adx_leave_noop();}
void adxt_start_memory_and_wait(void*a,void*b){void*t;adx_enter_noop();adxt_start_memory(a,b);t=adxt_get_output_handle(a);if(t){do{if(adx_output_status_zero_stub(t)==2)break;adxt_service_players();}while(adxt_GetStat(a)!=5);}adx_leave_noop();}
void adxt_start_memory_index_and_wait(void*a,void*b,s32 c){void*t;adx_enter_noop();adx_enter_noop();adxt_StartMemIdx(a,b,c);adx_leave_noop();t=adxt_get_output_handle(a);if(t){do{if(adx_output_status_zero_stub(t)==2)break;adxt_service_players();}while(adxt_GetStat(a)!=5);}adx_leave_noop();}