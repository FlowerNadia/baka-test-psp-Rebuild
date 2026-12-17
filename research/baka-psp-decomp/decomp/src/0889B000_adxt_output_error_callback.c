extern volatile s32 D_0895CEF0;
extern char D_08949BA0;
extern volatile s32 adxt_tick_count;
extern void adx_report_error(s32);
extern s32 adxt_service_players(void);
void adxt_set_global_word_cef0(s32 a) { D_0895CEF0 = a; }
char *adxt_get_version_pointer(void) { return &D_08949BA0; }
s32 adxt_output_error_callback(s32 a, s32 b) { adx_report_error(b); }
s32 adxt_tick_and_service(void) { adxt_tick_count += 1; return adxt_service_players(); }