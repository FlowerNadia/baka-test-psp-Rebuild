typedef struct { u8 pad[3]; u8 flag; s32 pad4[10]; s32 v2c,v30,v34,v38,v3c,v40,v44; u8 pad48[0x58]; s32 va0,va4,va8,vac; } ResetState;
void adxsjd_reset_counters(volatile ResetState *a) { a->v38=0x7fffffff; a->v3c=-1; a->vac=0; a->va0=0; a->v2c=0; a->v30=0; a->v34=0; a->v40=0; a->v44=0; a->flag=0; a->va8=0; }
typedef struct { s32 unk0; void *handle; s32 value; s32 slots[4]; } ObjectPrefix;
extern void adxb_set_ahx_input_stream(void *);
extern void adxb_destroy(void *);
extern void adx_lock_type_1(void);
extern void adx_unlock_type_1(void);
extern void *memset(void *, int, unsigned int);
void adxsjd_destroy(ObjectPrefix *a) { if(a) { if(a->handle) { void *p=a->handle; a->handle=0; adxb_destroy(p); } adx_lock_type_1(); memset(a,0,0xB4); adx_unlock_type_1(); } }
void adxsjd_set_input_stream(ObjectPrefix *a,s32 b) { a->value=b; adxb_set_ahx_input_stream(a->handle); }
void adxsjd_set_channel_output(s32 a,s32 b,s32 c) { ((ObjectPrefix *)(a+b*4))->slots[0]=c; }