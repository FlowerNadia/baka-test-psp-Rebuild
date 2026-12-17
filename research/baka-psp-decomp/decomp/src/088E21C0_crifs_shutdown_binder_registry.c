extern void crifs_format_id_path(char *, u16, char *, s32);
extern void adxt_start_filename_loop(void *, char *);
extern void cri_report_error_code(s32, char *, s32);
extern char D_0895180C[];
extern char D_08951818[];
extern s64 crifs_get_path_size64(char *);
extern void *crifs_binder_lock;
extern void cri_cs_destroy_lwmutex(void *);
extern void crifs_clear_binder_registry(void);
void adx_start_seamless_stream_by_id(void *p, char *a, u16 id);
s32 crifs_get_path_size_high(char *p);
s32 crifs_get_path_size_low(char *p);
void crifs_shutdown_binder_registry(void)
{
  void *new_var;
  if (crifs_binder_lock)
  {
    new_var = crifs_binder_lock;
    cri_cs_destroy_lwmutex(new_var);
    crifs_binder_lock = 0;
  }
  crifs_clear_binder_registry();
}
