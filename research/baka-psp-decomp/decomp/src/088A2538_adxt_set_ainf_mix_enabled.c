extern void adx_enter_noop(void), adx_leave_noop(void);
extern void adxt_store_ainf_mix_flag(s32,s32);
extern void adx_parse_ainf_chunk(s32,s32,s32*,void*,s32*,void*);
extern u8 adxt_ainf_scratch[16];
extern s32 adxt_default_server_frequency,adxt_last_server_frequency;
void adxt_set_ainf_mix_enabled(s32 a,s32 b){adx_enter_noop();adxt_store_ainf_mix_flag(a,b);adx_leave_noop();}
s8 adxt_get_ainf_mix_enabled(s8 *a){s8 v;adx_enter_noop();v=a[0xA9];adx_leave_noop();return v;}
void *adxt_extract_ainf_data(s32 a){s32 n; s32 x; u8 tmp[16];void *p;adx_enter_noop();p=adxt_ainf_scratch;adx_parse_ainf_chunk(a,0x800,&n,p,&x,tmp);if(!n)p=NULL;adx_leave_noop();return p;}
void adxt_set_default_server_frequency(s32 a){adx_enter_noop();adxt_last_server_frequency=a;adxt_default_server_frequency=a;adx_leave_noop();}