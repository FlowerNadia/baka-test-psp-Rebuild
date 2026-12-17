typedef struct {s8 active,b1,b2,count;void *p4;u32 w8;void *pc;u8 pad[0x32];s16 pan[2];s16 balance;u8 rest[0x7c];} AudioSlot;
extern AudioSlot adxt_handle_pool[];extern s32 adxt_force_center_pan;
extern char D_0894A1C4[],D_0894A1F0[],D_0894A220[];
extern void adx_report_error(char*);extern void adxt_SetOutPan(AudioSlot*,s32,s32);extern void adx_output_set_balance_noop(void*,s32);
typedef struct {AudioSlot*p;} Handle;
static s32 getPan(Handle h,s32 ch){AudioSlot*p=h.p;if(!p){adx_report_error(D_0894A1C4);return 0;}return p->pan[ch];}
static AudioSlot* getEnd(Handle h){return h.p+16;}
void adxt_set_force_center_pan(s32 mode){
AudioSlot*p=adxt_handle_pool,*end;Handle initial;s32 i;s32 hi=15,lo=-15,one=1;char *err;adxt_force_center_pan=mode;initial.p=p;end=getEnd(initial);
for(;(s32)p<(s32)end;p++){
if(p->active==one){Handle h;s32 v;h.p=p;for(i=0;i<p->count;i++)adxt_SetOutPan(p,i,getPan(h,i));
if(h.p)v=h.p->balance;else{err=D_0894A220;adx_report_error(err);v=0;}
if(!h.p){err=D_0894A1F0;adx_report_error(err);}else{if(v<lo)h.p->balance=lo;else if(v>15)h.p->balance=hi;else h.p->balance=v;if(!adxt_force_center_pan)adx_output_set_balance_noop(h.p->pc,h.p->balance);else adx_output_set_balance_noop(h.p->pc,0);}
}}}
