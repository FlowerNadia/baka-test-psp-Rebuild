extern s32 cri_ms_notify_arg;
extern s32 cri_ms_change_latch;
s32 cri_ms_has_latched_change(void)
{
  s32 a = cri_ms_notify_arg;
  s32 r = 1;
  s32 *new_var;
  switch (a)
  {
    case 1:
      if (cri_ms_change_latch != a)
    {
      goto fail;
    }
      break;

    default:
      goto fail;

  }

  return r;
  fail:
  r = 0;

  new_var = &r;
  return *new_var;
}
