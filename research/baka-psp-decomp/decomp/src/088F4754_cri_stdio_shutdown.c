extern s32 cri_stdio_initialized;
extern s32 cri_stdio_pool;
extern char D_08953EA8[];
extern char D_08953E6C[];
extern char D_08953E30[];
extern char D_08953E60[];
extern char D_08953E24[];
extern void cri_report_error_code(s32, char *, s32);
extern void cri_report_error(s32, char *);
extern s32 handle_manager_work_size(s32, s32);
extern s32 handle_manager_create(s32, s32, void *, s32);
extern void *cri_memset(void *, s32, s32);
extern void cri_stdio_destroy_pool(void);
s32 cri_stdio_calc_work_size(s32, s32 *);
s32 cri_stdio_shutdown(void);
s32 cri_stdio_shutdown(void)
{
  if (!cri_stdio_initialized)
  {
    cri_report_error(0, D_08953E6C);
    return -1;
  }
  if (cri_stdio_initialized)
  {
    cri_stdio_destroy_pool();
    cri_stdio_initialized = 0;
    return 0;
  }
  else
  {
    cri_stdio_destroy_pool();
    cri_stdio_initialized = 0;
    return 0;
  }
}
