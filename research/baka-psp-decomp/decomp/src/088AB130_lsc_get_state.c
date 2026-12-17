/* identical to adxt_GetStat (matched), with its names changed by decompdecomp */
extern s32 adx_log_mode,adxt_time_mode,adxt_time_rate_scale;
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),adxt_Stop(s32),lsc_report_error(char*);
extern char D_0894B558[];
extern void libc_printf(char*);
#ifdef __GNUC__
typedef __builtin_va_list va_list;
extern void libc_vsprintf(char*,const char*,va_list);
void adx_log_unless_mode_two(const char *fmt,...) {char buf[128];va_list ap;__builtin_va_start(ap,fmt);if(adx_log_mode!=2){libc_vsprintf(buf,fmt,ap);libc_printf(buf);}__builtin_va_end(ap);}
#else
extern void libc_vsprintf(void*,s32,s32*);
void adx_log_unless_mode_two(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h) {char buf[128];s32 args[7];args[0]=b;args[1]=c;args[2]=d;args[3]=e;args[4]=f;args[5]=g;args[6]=h;if(adx_log_mode!=2){libc_vsprintf(buf,a,args);libc_printf(buf);}}
#endif
void adxt_stop_player(s32 a){lsc_entry_hook_noop();adxt_Stop(a);lsc_exit_hook_noop();}
s32 lsc_get_state(s8 *p){s32 r=-1;lsc_entry_hook_noop();if(p)r=p[1];else lsc_report_error(D_0894B558);lsc_exit_hook_noop();return r;}
void adxt_set_time_mode(s32 a){lsc_entry_hook_noop();if(a==1)adxt_time_rate_scale=5994;else if(a==2)adxt_time_rate_scale=5000;adxt_time_mode=a;lsc_exit_hook_noop();}