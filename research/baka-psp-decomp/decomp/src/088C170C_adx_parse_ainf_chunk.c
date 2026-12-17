#define SW16(v) (__builtin_allegrex_ext((v), 8, 8) | ((v) << 8))
#define SW32(v) (s32)(((u32)(v) >> 24) | (((v) >> 8) & 0xFF00) | (((v) << 8) & 0xFF0000) | ((v) << 24))

static inline s16 sw16_s16(s16 v) {
  return (s16)SW16(v);
}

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

s32 adx_parse_ainf_chunk(u8 *p, s32 len, s32 *length, u8 *info, s16 *count, s16 *dims) {
  u8 ver, flags;
  s32 ret, need, off, w0;
  s16 h, r0, r1, r2, r3;
  u32 marker;

  *length = 0;
  ret = get_ver(p, len, &ver, &flags);
  if (ret < 0) return ret;

  need = 0x3C;
  if (ver == 4) need = 0x48;
  if (__builtin_expect(len < need, 1)) return -1;
  {
    s16 hc = *(s16 *)(p + 2);
    h = (s16)SW16(hc);
  }
  if (h < need - 4) return -1;

  off = 0x14;
  if (ver == 4) off = 0x20;
  off += 2;
  r0 = *(s16 *)(p + off);
  off += 2;
  if (sw16_s16(r0) != 0) off += 0x14;

  marker = ((u32)p[off] << 24) | ((u32)p[off + 1] << 16) | ((u32)p[off + 2] << 8) | (u32)p[off + 3];
  off += 4;
  if (marker != 0x41494E46) return -2;

  w0 = *(s32 *)(p + off);
  off += 4;
  *length = SW32(w0);

  __builtin_memcpy(info, p + off, 16);
  off += 16;

  r1 = *(s16 *)(p + off);
  off += 4;
  *count = (s16)SW16(r1);
  r2 = *(s16 *)(p + off);
  off += 2;
  dims[0] = (s16)SW16(r2);
  r3 = *(s16 *)(p + off);
  dims[1] = (s16)SW16(r3);
  return 0;
}
