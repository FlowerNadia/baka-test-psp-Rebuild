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
void adxt_set_lsc_service_callbacks(void (*a)(void *),void *b,void (*c)(void *),void *d) { adxt_before_lsc_context=b; adxt_before_lsc_callback=a; adxt_after_lsc_callback=c; adxt_after_lsc_context=d; }
void adxt_service_lsc(void) { adx_enter_noop(); if(adxt_before_lsc_callback) adxt_before_lsc_callback(adxt_before_lsc_context); lsc_service_all(); if(adxt_after_lsc_callback) adxt_after_lsc_callback(adxt_after_lsc_context); adx_leave_noop(); }
void adxt_ResetEntry(AdxtEntry *a) { adx_enter_noop(); if(!a) adx_report_error(D_08949DA8); else if(!a->flag) lsc_reset_queue_if_stopped(a->entry); adx_leave_noop(); }
s32 adxt_GetNumFiles(AdxtEntry *a) { s32 r=-1; adx_enter_noop(); if(!a) adx_report_error(D_08949D7C); else r=lsc_get_queue_count(a->entry); adx_leave_noop(); return r; }