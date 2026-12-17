extern char D_00000070[];
extern s32 libc_default_reent;
extern u32 libc_vfprintf_dispatch(void *, const char *, char *);
typedef struct {char *ptr;s32 cnt;u32 size;u16 flags,pad;char *base;u32 size2;s32 rest[16];} Stream;
u32 libc_format_bounded(char *a, u32 n, const char *fmt, ...)
{
  union {
    char frm[4];
    Stream s;
  } u;
  char *ap;
  u32 r;
  u.s.flags = 0x208;
  u.s.ptr = a;
  u.s.base = a;
  u.s.size = n;
  u.s.size2 = n;
  u.s.rest[15] = libc_default_reent;
  ap = (u.frm + (((u32)D_00000070) & 0xFFFF)) + 8;
  r = libc_vfprintf_dispatch(&u.s, fmt, ap);
  if (r < n) {
    *u.s.ptr = 0;
  } else if (n < r) {
    r = -1;
  }
  return r;
}