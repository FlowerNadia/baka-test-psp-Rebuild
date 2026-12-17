typedef struct {u8 pad;volatile u8 state,mode;u8 pad2[0xa5];volatile u8 flag;u8 pad3[3];s32 name;volatile s32 base,zero,first,last;} Range;
extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(char*),adxt_stop_player(void*),crw_strcpy_ignoring_capacity(s32,s32,void*),adxt_set_zero_skip(void*,s32);
extern char D_0894FE68[];
#define F(p,o,t) (*(t*)((u8*)(p)+(o)))
void adxt_start_file_range(void*p,void*n,s32 a,s32 b){adx_enter_noop();if((p==0)|(n==0)){adx_report_error(D_0894FE68);}else{adxt_stop_player(p);crw_strcpy_ignoring_capacity(F(p,0xac,s32),256,n);((Range*)p)->first=a;((Range*)p)->base=F(p,0xac,s32);((Range*)p)->last=b;((Range*)p)->flag=1;((Range*)p)->zero=0;((Range*)p)->state=1;((Range*)p)->mode=0;adxt_set_zero_skip(p,0);}adx_leave_noop();}