typedef struct { s8 pad0; s8 flag; char pad2[0x92]; void *entry; } AdxtEntry;
extern void (*adxt_before_lsc_callback)(void *);
extern void *adxt_before_lsc_context;
extern void (*adxt_after_lsc_callback)(void *);
extern void *adxt_after_lsc_context;
extern char D_08949DA8[], D_08949D7C[];
void adx_enter_noop(void);
void adx_leave_noop(void);
void lsc_service_all(void);
void lsc_reset_queue_if_stopped(void *);
s32 lsc_get_queue_count(void *);
void adx_report_error(char *);
void adxt_set_lsc_service_callbacks(void (*a)(void *),void *b,void (*c)(void *),void *d) { adxt_before_lsc_callback=a; adxt_before_lsc_context=b; adxt_after_lsc_callback=c; adxt_after_lsc_context=d; }
void adxt_service_lsc(void) { adx_enter_noop(); if(adxt_before_lsc_callback) adxt_before_lsc_callback(adxt_before_lsc_context); lsc_service_all(); if(adxt_after_lsc_callback) adxt_after_lsc_callback(adxt_after_lsc_context); adx_leave_noop(); }
void adxt_ResetEntry(AdxtEntry *a) { adx_enter_noop(); if(!a) adx_report_error(D_08949DA8); else if(!a->flag) lsc_reset_queue_if_stopped(a->entry); adx_leave_noop(); }
s32 adxt_GetNumFiles(AdxtEntry *a) { s32 r=-1; adx_enter_noop(); if(!a) adx_report_error(D_08949D7C); else r=lsc_get_queue_count(a->entry); adx_leave_noop(); return r; }
typedef __builtin_va_list va_list;
#define va_start(a,b) __builtin_va_start(a,b)
#define va_end(a) __builtin_va_end(a)
extern s32 adx_log_mode;
void libc_vsprintf(char *, const char *, va_list);
void libc_printf(char *);
void adx_log_unless_mode_two(const char *fmt, ...) { char buf[128]; va_list ap; va_start(ap,fmt); if(adx_log_mode!=2) {libc_vsprintf(buf,fmt,ap);libc_printf(buf);} va_end(ap); }
void adx_log_mode_zero(const char *fmt, ...) { char buf[128]; va_list ap; va_start(ap,fmt); if(adx_log_mode==0) {libc_vsprintf(buf,fmt,ap);libc_printf(buf);} va_end(ap); }
