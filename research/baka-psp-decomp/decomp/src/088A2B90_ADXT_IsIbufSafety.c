extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void),adx_enter_noop(void),adx_leave_noop(void);
extern void adx_report_error(char*,...);
extern char D_0894A364[],D_0894A3C8[];
extern s32 adxt_GetNumSmplObuf(void*,s32);
typedef struct {char pad[0x18];s32 v18;char pad2[0x18];s32 v34;} Obj;
typedef struct {char pad[0x14];void *input;char pad2[0x26];s16 low;} Reload;
void adxstmf_set_boundary_sector(Obj*a,s32 b){adxstmf_enter_noop();if(b>=0)a->v34=b;else {s32 v=a->v18;a->v34=v;}adxstmf_leave_noop();}
s32 adxt_get_input_sectors_internal(Reload*p){s32 r;void *b;if(!p){adx_report_error(D_0894A364);r=-1;goto done;}b=p->input;r=0;if(b)goto get;done:return r;get:return (*(s32 (**)(void*,s32))((char*)*(void**)b+0x24))(b,1)/2048;}
s32 adxt_get_output_samples(void*p,s32 n){s32 r;adx_enter_noop();r=adxt_GetNumSmplObuf(p,n);adx_leave_noop();return r;}
s32 ADXT_IsIbufSafety(Reload*p){s32 r=-1;adx_enter_noop();if(!p)adx_report_error(D_0894A3C8);else{r=0;if(p->input){s32 n=(*(s32 (**)(void*,s32))((char*)*(void**)p->input+0x24))(p->input,1);r=1;if(n<(p->low<<11))r=0;}}adx_leave_noop();return r;}