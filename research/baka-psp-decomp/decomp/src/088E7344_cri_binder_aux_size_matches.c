extern void cri_binder_bind_files_internal(int, int, int, int, int, int, int);
void cri_binder_bind_single_file(int a, int b, int c, int d, int e, int f);
void cri_binder_bind_file_list(int a, int b, int c, int d, int e, int f);
extern char D_0895217C[];
extern void cri_report_error_code(int, char *, int);
int cri_binder_calc_directory_work_size(int a, int b, int *p);
extern int cpk_mount_get_io_handle(void *);
extern void cri_io_resolve_device(int, int *, int *);
extern void cri_io_get_size(int, int, int *);
int cri_binder_aux_size_matches(char *p)
{
  struct
  {
    int a;
    int b;
    int c;
  } out;
  int t;
  int r;
  int v;
  struct
  {
    int a;
    int b;
    int c;
  } *new_var;
  char *q;
  v = *((int *) (p + 0x14));
  q = *((char **) (p + 0x1e0));
  if (!(v != 0))
  {
    t = cpk_mount_get_io_handle(p + 0x20);
    new_var = &out;
    cri_io_resolve_device(*((int *) (p + 0x1d0)), &out.a, &out.b);
    r = 0;
    if (((out.b == 0) | (t == 0)) == 0)
    {
      cri_io_get_size(out.b, t, &out.c);
      v = (*new_var).c;
      goto compare;
    }
  }
  else
  {
    compare:
    r = v == (*((int *) (q + 0x1c)));

  }
  return r;
}
