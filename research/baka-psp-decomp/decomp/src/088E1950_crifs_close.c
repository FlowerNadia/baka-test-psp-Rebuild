extern void cri_copy_path_if_fits(char *, s32, char *);
extern void cri_append_cstring_checked(char *, s32, char *);
extern void cri_zero_memory(void *, s32);
extern void cri_report_error_code(void *, char *, s32);
extern void cri_loader_set_auto_close(void *, s32);
extern void cri_loader_destroy(void *);
extern char crifs_base_path[];
extern char D_089516D8[];
extern char D_089516E4[];
extern char D_089516F0[];
typedef struct StreamE
{
  char first;
  char pad[3];
  void *handle;
  s32 x8;
  s32 xc;
  s32 size;
  s32 pos;
  char rest[16];
} StreamE;
void crifs_prepend_base_path(char *d, s32 n, char *p);
void crifs_close(StreamE *p)
{
  void *new_var;
  if (!p)
  {
    cri_report_error_code(p, D_089516D8, -2);
    return;
  }
  if (p->handle)
  {
    new_var = p->handle;
    cri_loader_set_auto_close(new_var, 1);
    cri_loader_destroy(p->handle);
    p->handle = 0;
  }
  p->first = 0;
  cri_zero_memory(p, 40);
}

s32 crifs_seek_sectors(StreamE *p, s32 off, s32 whence);
s32 crifs_tell_sectors(StreamE *p);
