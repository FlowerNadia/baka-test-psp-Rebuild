extern s32 adx_parse_loop_record(void *, s32, s32 *, s16 *, s16 *, s32 *, s32 *, s32 *, s32 *);
s32 adx_get_adjusted_loop_samples(void *p, s32 n, s16 *out, s32 *a, s32 *b)
{
  struct
  {
    s16 v10;
    s16 v12;
    s32 v14;
    s32 v18;
    s32 v1c;
    s32 v20;
    s32 v24;
  } v;
  adx_parse_loop_record(p, n, &v.v14, &v.v10, &v.v12, &v.v18, &v.v1c, &v.v20, &v.v24);
  if (v.v10 != 1)
  {
    v.v10 = 0;
  }
  *out = v.v10;
  if (v.v10)
  {
    s32 pos = v.v14;
    s32 aligned = pos + (((u32) (pos >> 31)) >> 21);
    if (aligned)
    {
      aligned = __builtin_allegrex_ins(aligned, 0, 0, 11);
      aligned = pos - aligned;
    }
    else
    {
      aligned = __builtin_allegrex_ins(aligned, 0, 0, 11);
      aligned = pos - aligned;
    }
    s32 rem = aligned;
    *a = v.v18 - rem;
    *b = v.v20 - rem;
  }
  else
  {
    *b = 0;
    *a = 0;
  }
  return 0;
}
