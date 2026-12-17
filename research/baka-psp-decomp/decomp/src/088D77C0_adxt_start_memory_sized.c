extern char D_0894FE98[],D_0894FEC4[];
extern void adx_enter_noop(void),adx_leave_noop(void),adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern void adxt_stop_player(void*),adxt_start_decoder_sj(void*,void*),adxt_set_zero_skip(void*,s32);
extern void *sjmem_create(void*,s32);
void adxt_start_memory_sized(char*p,void*q,s32 n){void*r;adx_enter_noop();if(((p==0)|(q==0))||n<0){adx_report_error(D_0894FE98);}else{adxt_stop_player(p);adx_lock_type_1();r=sjmem_create(q,n);if(r){p[2]=2;adxt_start_decoder_sj(p,r);adxt_set_zero_skip(p,0);adx_unlock_type_1();}else{adx_unlock_type_1();adx_report_error(D_0894FEC4);}}adx_leave_noop();}