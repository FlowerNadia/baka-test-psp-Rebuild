typedef struct
{
  s32 type;
  s32 x[3];
} IoKind;
typedef s32 (*IoDispatch)(void *, IoKind *, void *);
extern IoDispatch cri_io_device_resolver;
extern s32 cri_io_pool_initialized;
extern void *cri_io_handle_pool;
extern char D_08952EE8[];
extern char D_08952F14[];
extern char D_08952EB0[];
s32 cri_psp_io_handle_size(void);
s32 handle_manager_work_size(s32, s32);
s32 cri_psp_io_classify_path(void *, IoKind *);
s32 cri_native_io_getstat(void *, void *);
s32 cri_io_default_device_resolver(void *, IoKind *, void *);
void cri_report_error(s32, char *, ...);
void cri_report_error_arg(s32, char *, ...);
void handle_manager_destroy(void *);
inline s32 inline_fn(s32 arg0)
{
  return arg0;
}

s32 cri_io_handle_pool_work_size(s32 n)
{
  s32 r = 0;
  if (n > 0)
  {
    s32 a = inline_fn(cri_psp_io_handle_size());
    if (a < 24)
    {
      a = 24;
    }
    r = handle_manager_work_size(a, n);
  }
  return r;
}

void cri_io_handle_pool_shutdown(void);
s32 cri_io_resolve_device(void *path, IoKind *kind, void *io);
s32 cri_psp_io_exists(void *path, s32 *out);
