extern s32 ahx_allocation_table;
extern char D_0894FE98[],D_0894FEC4[];
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern void adxt_stop_player(void*),adxt_start_decoder_sj(void*,void*),adxt_set_zero_skip(void*,s32),adxt_service_players(void),adxt_StartMemIdx(void*,void*,s32);
extern void *sjmem_create(void*,s32),*adxt_get_output_handle(void*);
extern s32 adx_output_status_zero_stub(void*),adxt_GetStat(void*);
extern void adxt_start_memory(void*,void*);
void adxt_start_memory_and_wait(void*a,void*b){void*t;adx_enter_noop();adxt_start_memory(a,b);t=adxt_get_output_handle(a);if(t){while(adx_output_status_zero_stub(t)!=2){adxt_service_players();if(adxt_GetStat(a)==5)break;}}adx_leave_noop();}
