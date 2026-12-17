extern s32 pspm_output_handle[];
extern void pspmout_stop(s32);
extern void pspm_stop_player(void *);
extern void pspm_enter_critical(void);
extern void pspm_leave_critical(void);
extern void pspm_resampler_start(s32);
extern void pspm_resampler_set_paused(s32, s32);
void pspm_stop_output(s32 a);
void pspm_start_player(void *a);
void pspm_set_player_paused(void *a, s32 b);
s32 pspm_get_channel_volume(void *a, u32 b)
{
  s32 r = -1;
  char *new_var;
  if (a)
  {
    if (b < 2)
    {
      new_var = ((char *) a) + (b * 4);
      r = *((s32 *) (new_var + 0x38));
    }
  }
  return r;
}
