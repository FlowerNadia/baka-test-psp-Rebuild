typedef struct { union {u32 word;s8 bytes[4];} head; void *p4; void *p8; u8 padC[0xC]; s32 v18;u8 pad1C[0xC];s32 v28,v2c;u8 pad30[4];volatile s32 v34;volatile s32 v38;u8 pad3C[0xF];s8 v4b,v4c;u8 pad4D[3];volatile s32 v50;u8 pad54[0xC];s32 v60;} Obj8;
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void),adxstmf_lock(void),adxstmf_unlock(void);
static __inline__ __attribute__((always_inline)) void reset(Obj8*a){s8 state; s32 limit=a->v18; a->v38=0;state=3;a->v50=0;if(limit!=0)state=2;a->head.bytes[1]=state;a->v4b=1;a->head.bytes[2]=0;a->v28=0;a->v2c=0;}
s32 adxstmf_start_read(Obj8 *a) {adxstmf_enter_noop();adxstmf_lock();reset(a);a->v60=0xFFFFF;adxstmf_unlock();adxstmf_leave_noop();return 1;}
extern volatile s32 adxt_default_boundary_sector;
void adxt_set_default_boundary_sector(s32 a){adxt_default_boundary_sector=a;}
extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 adxt_Create(s32,s32,s32);
s32 adxt_create_mono_player(s32 a,s32 b){s32 r;adx_enter_noop();r=adxt_Create(1,a,b);adx_leave_noop();return r;}
extern void (*adxt_ahx_detach_callback)(void);
void adxt_invoke_ahx_detach(void){if(adxt_ahx_detach_callback)adxt_ahx_detach_callback();}