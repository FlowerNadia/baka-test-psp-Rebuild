#define SW16(v) (__builtin_allegrex_ext((v), 8, 8) | ((v) << 8))
#define SW32(v) (s32)(((u32)(v) >> 24) | (((v) >> 8) & 0xFF00) | (((v) << 8) & 0xFF0000) | ((v) << 24))

static inline s32 get_ver(void *p, s32 n, u8 *out, u8 *out2) {
  u16 a;
  s16 c;
  if (n < 20) return -1;
  a = *(u16 *)p;
  if ((u16)((a >> 8) | (a << 8)) != 0x8000) return -2;
  c = *(s16 *)((u8 *)p + 2);
  if ((s16)SW16(c) < 16) return -1;
  *out = *((u8 *)p + 18);
  *out2 = *((u8 *)p + 19);
  return 0;
}

s32 adx_parse_loop_record(u8 *p, s32 len, s32 *a, s16 *b, s16 *c, s32 *d, s32 *e, s32 *f, s32 *g) {
  u8 ver, flags;
  s32 ret, need, off, w0, w1, w2, w3;
  s16 h, r0, r1, r2;
  s32 v0, v1;

  *b = 0;
  ret = get_ver(p, len, &ver, &flags);
  if (ret < 0) return ret;

  need = 0x30;
  if (ver == 4) need = 0x3C;
  if (__builtin_expect(len < need, 1)) return -1;
  {
    s16 hc = *(s16 *)(p + 2);
    h = (s16)SW16(hc);
  }
  if (h < need - 4) return -1;

  off = 0x14;
  if (ver == 4) off = 0x20;
  r0 = *(s16 *)(p + off);
  off += 2;
  r1 = *(s16 *)(p + off);
  off += 2;
  v0 = SW16(r0);
  v1 = SW16(r1);
  *a = (s16)v0;
  *b = (s16)v1;
  if ((s16)v1 != 1) return -2;

  off += 2;
  r2 = *(s16 *)(p + off);
  off += 2;
  w0 = *(s32 *)(p + off);
  off += 4;
  *d = SW32(w0);
  w1 = *(s32 *)(p + off);
  off += 4;
  *e = SW32(w1);
  w2 = *(s32 *)(p + off);
  off += 4;
  *f = SW32(w2);
  *c = (s16)SW16(r2);
  w3 = *(s32 *)(p + off);
  *g = SW32(w3);
  return 0;
}