extern void acs_start_filename_loop(void *, char *);
extern void crifs_format_id_path(char *, u16, char *, s32);
extern void cri_report_error_code(void *, char *, ...);
extern void cri_report_error(void *, char *, ...);
extern void cri_zero_memory(char *, s32);
extern s32 libc_cstring_length(char *);
extern s32 crifs_find_after_colon(char *, s32);
extern void cri_copy_path_if_fits(char *, s32, char *);
extern void cri_binder_ensure_trailing_separator(char *, s32, s32, s32);
extern char D_089517B8[];
extern char D_08951800[];
extern char D_089517C4[];
extern char crifs_base_path[256];
typedef struct
{
  char pad[28];
  s32 value;
} GetterObject;
void acssnd_start_loop_by_id(void *p, char *a, u16 id);
s32 crifs_get_sectors_read(GetterObject *p);
s32 crifs_get_sectors_read_or_zero(GetterObject *p)
{
  s32 new_var;
  if (!p)
  {
    cri_report_error_code(0, D_08951800, -2);
    return 0;
  }
  return new_var = p->value;
}

void crifs_set_base_path(char *p);
