typedef struct {s32 unk0;void*handle;char pad[0x9c];s32 fieldA4,fieldA8,fieldAC;} Obj;
extern void adx_lock_type_1(void),adx_unlock_type_1(void);
s32 adxsjd_request_sample_adjustment(Obj*a,s32 b){adx_lock_type_1();if(b>0)a->fieldA8+=b;else a->fieldAC-=b;adx_unlock_type_1();return b;}