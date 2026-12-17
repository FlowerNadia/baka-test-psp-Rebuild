extern void adxt_service_players(void), adxt_init(void), ADXT_Finish(void);
extern s32 adxt_init_refcount;
extern void adx_enter_noop(void), adx_leave_noop(void);
extern s32 lsc_enqueue_file_range(s32, char *, s32, s32, s32);
extern void adx_report_error(char *, char *, s32, s32, s32), adx_report_error_pair(char *, char *);
extern char D_08949C9C[], D_08949CCC[];
s32 adxt_group2_server(void) { adxt_service_players(); return 0; }
void adxt_reinitialize(void) { while(adxt_init_refcount > 0) ADXT_Finish(); adxt_init(); }
s32 adxt_is_initialized(void) { return adxt_init_refcount != 0; }
void adxt_enqueue_file(void *p, char *name) {
adx_enter_noop();
if (!p) adx_report_error(D_08949C9C,name,0,0,0xFFFFF);
else if(lsc_enqueue_file_range(*(s32 *)((char *)p+0x94),name,0,0,0xFFFFF)<0) adx_report_error_pair(D_08949CCC,name);
adx_leave_noop();
}