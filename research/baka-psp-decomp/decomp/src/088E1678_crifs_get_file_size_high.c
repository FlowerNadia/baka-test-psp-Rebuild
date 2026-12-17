s32 adxstmf_close_async(void);
s32 adxstmf_open_range_async(s32, s32, s32, s32, s64);
s32 adxstmf_set_boundary_sector(s32, s32);
__inline static s64 widen_mul(s32 a, s32 b)
{
  return ((s64) a) * b;
}

void movie_reader_open_range(s32 a, s32 b, s32 c, s32 d, s32 e);
extern char D_089515C4[];
extern char D_089515D0[];
extern char D_089515DC[];
s32 cri_report_error_code(void *, char *, s32);
s64 crifs_get_file_size64(s64 *p);
s32 crifs_get_file_size_high(s32 *p)
{
  long long new_var;
  if (p)
  {
    return p[3];
  }
  cri_report_error_code(p, D_089515D0, -2);
  new_var = 0;
  return new_var;
}

s32 crifs_get_file_size_low(s32 *p);
