extern void adx_decode_pool_finish(void),adx_decode_pool_init(void),adx_decode_job_free(void*);
extern void*memset(void*,s32,u32);
extern s32 adxb_init_refcount,adxb_allow_unaligned_header,adxt_peak_pool_refcount;
extern u8 adxb_decoder_pool[],adxt_peak_pool[];
void adxb_pool_finish(void){adx_decode_pool_finish();adxb_init_refcount--;memset(adxb_decoder_pool,0,0xF40);}
void adxb_pool_init(void){adx_decode_pool_init();adxb_init_refcount++;memset(adxb_decoder_pool,0,0xF40);adxb_allow_unaligned_header=0;}
typedef struct {s16 state;u8 pad[6];void*handle;u8 rest[232];} Record;
void adxb_destroy(Record*p){if(p){void*h=p->handle;p->handle=0;adx_decode_job_free(h);memset(p,0,0xF4);p->state=0;}}
void adxt_peak_pool_finish(void){if(--adxt_peak_pool_refcount==0)memset(adxt_peak_pool,0,0x300);}