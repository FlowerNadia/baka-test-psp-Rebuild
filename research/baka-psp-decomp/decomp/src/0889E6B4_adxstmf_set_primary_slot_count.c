extern volatile s32 adxstmf_primary_slot_count;
extern char D_08949BA0;
extern volatile s32 adxt_tick_count;
extern void adx_report_error(s32);
extern s32 adxt_service_players(void);
void adxstmf_set_primary_slot_count(s32 a)
{
  s32 new_var;
  new_var = a;
  adxstmf_primary_slot_count = new_var;
}

char *adxt_get_version_pointer(void);
s32 adxt_output_error_callback(s32 a, s32 b);
s32 adxt_tick_and_service(void);
