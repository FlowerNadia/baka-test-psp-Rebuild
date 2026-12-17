typedef struct {s8 active,mode;u8 pad[166];s32 pending,queued;u32 tail;} StreamEntry;
extern StreamEntry adxsjd_handle_pool[16];
extern void (*adxsjd_before_service_callback)(s32),(*adxsjd_after_service_callback)(s32);extern s32 adxsjd_before_service_context,adxsjd_after_service_context;
extern void adx_lock_type_1(void),adx_unlock_type_1(void);
extern void adxsjd_queue_silence(StreamEntry*),adxsjd_discard_pcm(StreamEntry*),adxsjd_step_decode(StreamEntry*),ADXB_DecodeHeader(StreamEntry*);
static __inline__ void process_entry(StreamEntry*p){
union {s32 word;s8 byte;} v;v.word=p->active;s32 active=v.word;if(v.byte==1){
if(p->pending>0){adx_lock_type_1();adxsjd_queue_silence(p);adx_unlock_type_1();}
if(p->mode==2)adxsjd_step_decode(p);else if(p->mode==active)ADXB_DecodeHeader(p);
if(p->queued>0){adx_lock_type_1();adxsjd_discard_pcm(p);adx_unlock_type_1();}
}}
void adxsjd_service_all(void){StreamEntry*p;if(adxsjd_before_service_callback)adxsjd_before_service_callback(adxsjd_before_service_context);p=adxsjd_handle_pool;do{process_entry(p);process_entry(p+1);p+=2;}while((s32)p<(s32)(adxsjd_handle_pool+16));if(adxsjd_after_service_callback)adxsjd_after_service_callback(adxsjd_after_service_context);}