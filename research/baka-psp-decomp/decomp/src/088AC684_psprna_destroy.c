extern void (*D_08ADB1B4)(s32,s32);
extern s32 D_08ADB1B8,D_08ADB1BC;
void lsc_set_queue_empty_callback(void (*a)(s32,s32),s32 b,s32 c){if(!a){D_08ADB1B4=0;D_08ADB1B8=0;D_08ADB1BC=0;}else{D_08ADB1B4=a;D_08ADB1B8=b;D_08ADB1BC=c;}}
void lsc_notify_queue_empty(void){if(D_08ADB1B4) D_08ADB1B4(D_08ADB1B8,D_08ADB1BC);}
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_report_error(const char*);
extern char D_0894B790[];
void lsc_set_seamless_loop(void *p,s32 a){lsc_entry_hook_noop();if(p)*((s8*)p+3)=a;else lsc_report_error(D_0894B790);lsc_exit_hook_noop();}
typedef struct {s8 active;u8 pad[15];void *handle;} RNAState;
extern s32 pspm_destroy_player(void*);
void psprna_destroy(RNAState*p){void*q=p->handle;if(__builtin_expect(q!=0,0))pspm_destroy_player(q);p->active=0;}