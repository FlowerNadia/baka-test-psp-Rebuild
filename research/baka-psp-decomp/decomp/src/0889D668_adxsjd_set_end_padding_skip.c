extern s32 adx_log_mode;
void libc_vsprintf(void *,s32,s32 *); void libc_printf(void *);
void adx_log_mode_zero(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h) { char buf[128]; s32 args[7]; args[0]=b; args[1]=c; args[2]=d; args[3]=e; args[4]=f; args[5]=g; args[6]=h; if(!adx_log_mode){libc_vsprintf(buf,a,args);libc_printf(buf);} }
typedef struct { s32 unk0; void *handle; char pad[0x9c]; s32 fieldA4,fieldA8,fieldAC; } Obj;
extern void adxb_set_flag_ac(void *),adxb_set_key_words(void *,s32,s32,s32),adx_lock_type_1(void),adx_unlock_type_1(void);
void adxsjd_set_end_padding_skip(volatile Obj *a,s32 b) { a->fieldA4=b; adxb_set_flag_ac(a->handle); }
void adxsjd_set_key_words(Obj *a,s32 b,s32 c,s32 d) { adxb_set_key_words(a->handle,(s16)b,(s16)c,(s16)d); }
s32 adxsjd_request_sample_adjustment(Obj *a,s32 b) { adx_lock_type_1(); if(b>0) a->fieldA8+=b; else a->fieldAC-=b; adx_unlock_type_1(); return b; }