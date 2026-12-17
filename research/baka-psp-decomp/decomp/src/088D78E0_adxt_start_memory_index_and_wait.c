extern void adx_enter_noop(void),adx_leave_noop(void),adxt_service_players(void),adxt_StartMemIdx(void*,void*,s32);
extern void *adxt_get_output_handle(void*);
extern s32 adx_output_status_zero_stub(void*),adxt_GetStat(void*);
void adxt_start_memory_index_and_wait(void*a,void*b,s32 c){void*t;adx_enter_noop();adx_enter_noop();adxt_StartMemIdx(a,b,c);adx_leave_noop();t=adxt_get_output_handle(a);if(t){while(adx_output_status_zero_stub(t)!=2){adxt_service_players();if(adxt_GetStat(a)==5)break;}}adx_leave_noop();}