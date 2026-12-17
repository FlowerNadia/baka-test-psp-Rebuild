typedef struct AudioObj {u8 p0[8]; s32 handle; u8 pC[4]; s32 next; u8 p14[0x28]; s16 a,b;} AudioObj;
extern s32 adxt_default_boundary_sector;
extern s32 adxstmf_set_refill_limits(s32,s32,s32);
extern void adxstmf_set_boundary_sector(s32,s32);
extern void adxstmf_set_boundary_callback(s32,s32,s32);
extern void adxstmf_set_sector_position(s32,s32);
extern void adxstmf_stop_async(s32);
extern void adxstmf_close_async(s32);
extern void adxstmf_open_range_async(s32,s32,s32,s32,s64);
extern void adxstmf_start_read(s32);
extern void adxt_start_decoder_sj(AudioObj*,s32);
static s64 widen_mul(s32 a,s32 b){return (s64)a*b;}
void adxt_start_sector_range(AudioObj *p,s32 a,s32 b,s32 c,s32 d){
 adxstmf_set_refill_limits(p->handle,p->b<<11,p->a<<11);
 adxstmf_set_boundary_sector(p->handle,adxt_default_boundary_sector);
 adxstmf_set_boundary_callback(p->handle,0,0);
 adxstmf_set_sector_position(p->handle,0);
 adxstmf_stop_async(p->handle);
 adxstmf_close_async(p->handle);
 adxstmf_open_range_async(p->handle,a,b,c,widen_mul(d,(s16)0x800));
 adxstmf_start_read(p->handle);
 adxt_start_decoder_sj(p,p->next);
}