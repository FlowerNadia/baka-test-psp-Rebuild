extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 lsc_enqueue_file_range(s32,char*,s32,s32,s32);
extern void adx_report_error(char*,...),adx_report_error_pair(char*,char*);
extern char D_08949C9C[],D_08949CCC[],D_0894A304[],D_0894A334[],D_0894A364[];
extern f32 D_08956FA8[];
extern void adxstmf_set_refill_limits(s32,s32,s32);
typedef struct {char pad[8];s32 stream;char pad2[8];void *input;char pad3[0x24];s16 high,low;} Reload;
void adxt_enqueue_file_range(void*p,char*name,s32 a,s32 b){adx_enter_noop();if(!p)adx_report_error(D_08949C9C,(s32)name,0,a,b);else if(lsc_enqueue_file_range(*(s32*)((char*)p+0x94),name,0,a,b)<0)adx_report_error_pair(D_08949CCC,name);adx_leave_noop();}
void adxt_ResetReloadTime(Reload*p){adx_enter_noop();if(!p)adx_report_error(D_0894A304);else {p->low=(s32)(p->high*D_08956FA8[1]);if(p->stream)adxstmf_set_refill_limits(p->stream,p->low<<11,p->high<<11);}adx_leave_noop();}
void adxt_SetReloadSct(Reload*p,s32 a){adx_enter_noop();if(!p)adx_report_error(D_0894A334);else{p->low=a;if(p->stream)adxstmf_set_refill_limits(p->stream,p->low<<11,p->high<<11);}adx_leave_noop();}
s32 adxt_get_input_sectors(Reload*p){s32 r=-1;adx_enter_noop();if(!p)adx_report_error(D_0894A364);else {r=0;if(p->input)r=(*(s32 (**)(void*,s32))((char*)*(void**)p->input+0x24))(p->input,1)/2048;}adx_leave_noop();return r;}