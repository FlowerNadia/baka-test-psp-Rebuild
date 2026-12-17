extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(char*,...);
extern char D_0894A304[];extern f32 D_08956FA8[];
extern void adxstmf_set_refill_limits(s32,s32,s32);
typedef struct{char pad[8];s32 stream;char pad2[0x30];s16 high,low;} Reload;
void adxt_ResetReloadTime(Reload*p){adx_enter_noop();if(!p)adx_report_error(D_0894A304);else {p->low=(s16)(p->high*0.85f);if(p->stream)adxstmf_set_refill_limits(p->stream,p->low<<11,p->high<<11);}adx_leave_noop();}