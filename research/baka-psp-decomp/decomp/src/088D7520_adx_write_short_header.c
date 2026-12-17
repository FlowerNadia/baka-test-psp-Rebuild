extern void adx_write_header_body(void*,void*);
extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(char*),adxt_stop_player(void*),crw_strcpy_ignoring_capacity(s32,s32,void*),adxt_set_zero_skip(void*,s32);
extern char D_0894FE68[];
typedef struct {s8 pad,state,mode;u8 pad3[0xa5];volatile s8 flag;u8 padA9[3];s32 handle,current,zero,start,end;} ADXR;
#define F(p,o,t) (*(t*)((u8*)(p)+(o)))
void adx_store_le16(u8*p,s16 v){p[1]=(v&0xff00)>>8;p[0]=v;}
s32 adx_write_short_header(u8*p,s32 n,s32*out,void*x){if(out)*out=0;if(n<36)return -1;{p[0]=128;p[3]=32;p[1]=0;p[2]=0;adx_write_header_body(p+4,x);*out=36;}return 0;}
static inline void set_state(ADXR*p){p->state=1;p->mode=0;}
static inline void range_start(ADXR*p,void*n,s32 a,s32 b){adx_enter_noop();if((p==0)|(n==0)){adx_report_error(D_0894FE68);}else{adxt_stop_player(p);crw_strcpy_ignoring_capacity(p->handle,256,n);p->flag=1;p->current=p->handle;p->zero=0;p->start=a;p->end=b;set_state(p);adxt_set_zero_skip(p,0);}adx_leave_noop();}
void adxt_start_file_range(ADXR*p,void*n,s32 a,s32 b){range_start(p,n,a,b);}
void adxt_start_file(ADXR*p,void*n){range_start(p,n,0,0xfffff);}