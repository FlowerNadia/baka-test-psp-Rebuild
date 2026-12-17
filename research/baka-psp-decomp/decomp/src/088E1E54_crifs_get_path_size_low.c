extern void crifs_format_id_path(char *, u16, char *, s32);
extern void adxt_start_filename_loop(void *, char *);
extern void *memset(void *, s32, u32);
extern void crifs_build_full_path(char *, s32, char *);
extern s32 crifs_resolve_binder(char *, s32 *);
extern void cri_binder_get_size_by_path(s32, s32, s64 *);
extern void cri_report_error_code(s32, char *, s32);
extern char D_0895180C[];
extern char D_08951818[];
s64 crifs_get_path_size64(char *);
void adx_start_seamless_stream_by_id(void *p, char *a, u16 id);
s32 crifs_get_path_size_high(char *p);
s32 crifs_get_path_size_low(char *p)
{
  if (p)
  {
    if (p)
    {
      return (s32) crifs_get_path_size64(p);
    }
    else
    {
      return (s32) crifs_get_path_size64(p);
    }
  }
  cri_report_error_code(0, D_08951818, -2);
  return 0;
}
