extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 adx_parse_ainf_chunk(s32,s32,s32*,void*,s32*,void*);
extern u8 adxt_ainf_scratch[16];
void *adxt_extract_ainf_data(s32 a){struct{u8 tmp[16];s32 x,n;}v;void*p;adx_enter_noop();p=adxt_ainf_scratch;adx_parse_ainf_chunk(a,0x800,&v.n,p,&v.x,v.tmp);if(!v.n)p=0;adx_leave_noop();return p;}