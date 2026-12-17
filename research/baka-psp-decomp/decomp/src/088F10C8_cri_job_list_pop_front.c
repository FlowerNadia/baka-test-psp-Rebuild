extern volatile s32 cri_hook_extension_ptr;
extern char cri_hook_extension_buffer[];
extern s32 libc_cstring_length(const char *);
extern s32 libc_strncmp(const char *, const char *, s32);
s32 cri_path_matches_hook_extension(char *a);
s32 *cri_job_list_pop_front(s32 *a)
{
  s32 *t = (s32 *) a[0];
  s32 *new_var;
  s32 *r = 0;
  if (t)
  {
    a[0] = t[0];
    t[0] = 0;
    a[1] = 0;
    r = t;
  }
  new_var = r;
  return new_var;
}

s32 *cri_job_list_pop_highest_priority(s32 *a);
extern volatile s32 cri_power_callback_id;
s32 cri_get_power_callback_id(void);
