extern s32 adx_requested_server_mode,adx_group4_thread_priority,adxstmf_tail_slot_start,adxstmf_tail_slot_count,adxstmf_init_refcount;
extern u8 adxstmf_stream_pool[];
void adx_set_server_mode(s32); void adx_init_service_threads(void*);
void *memset(void*,s32,u32);
s32 adx_init_server_mode(s32 a,void*p){s32 r=1;adx_set_server_mode(a==1?1:2);adx_requested_server_mode=a;if(a==1)adx_group4_thread_priority=-1;else if(a!=0 && a!=2)r=0;else adx_init_service_threads(p);return r;}
void adxstmf_set_tail_slot_count(s32 a){adxstmf_tail_slot_start=0x28-a;adxstmf_tail_slot_count=a;}
s32 adxstmf_init(void){if(++adxstmf_init_refcount==1)memset(adxstmf_stream_pool,0,0x1040);return 1;}
void adxstmf_finish(void){if(--adxstmf_init_refcount==0)memset(adxstmf_stream_pool,0,0x1040);}
