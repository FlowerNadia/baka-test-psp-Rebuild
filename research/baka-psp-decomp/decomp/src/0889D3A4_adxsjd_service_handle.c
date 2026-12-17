void adxb_set_decode_sample_limit(void*); void adxb_reset_decode(void*); void adx_lock_type_1(void); void adx_unlock_type_1(void);
void adxsjd_queue_silence(void*); void adxsjd_discard_pcm(void*); void ADXB_DecodeHeader(void*); void adxsjd_step_decode(void*);
#define W(p,o) (*(s32*)((u8*)(p)+(o)))
void adxsjd_start_header_decode(void *p) { *((u8*)p+1)=1; W(p,0x38)=0x7FFFFFFF; W(p,0x3C)=-1; W(p,0xA0)=0; W(p,0x2C)=0; W(p,0x30)=0; W(p,0x34)=0; W(p,0x40)=0; W(p,0x44)=0; *((u8*)p+3)=0; W(p,0xA8)=0; W(p,0xAC)=0; }
void adxsjd_set_decode_sample_limit(void*p,s32 x) {W(p,0x38)=x;adxb_set_decode_sample_limit(*(void**)((u8*)p+4));}
void adxsjd_stop(void*p) {adxb_reset_decode(*(void**)((u8*)p+4));*((u8*)p+1)=0;}
void adxsjd_service_handle(void*p) {
 if(W(p,0xA8)>0) {adx_lock_type_1();adxsjd_queue_silence(p);adx_unlock_type_1();}
 if(*((s8*)p+1)==2)adxsjd_step_decode(p);else if(*((s8*)p+1)==1)ADXB_DecodeHeader(p);
 if(W(p,0xAC)>0) {adx_lock_type_1();adxsjd_discard_pcm(p);adx_unlock_type_1();}
}
