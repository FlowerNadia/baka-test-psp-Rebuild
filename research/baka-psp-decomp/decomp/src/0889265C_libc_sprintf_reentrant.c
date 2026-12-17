extern char D_7FFFFFFF[];
extern char D_00000060[];
extern s32 libc_vfprintf_dispatch(void *, const char *, char *);
typedef struct
{
  char *ptr;
  s32 cnt;
  s32 size;
  u16 flags;
  u16 pad;
  char *base;
  s32 size2;
  s32 a[2];
  void (*cb)(void);
  s32 b[3];
  s32 zero34;
  s32 c[4];
  s32 zero48;
  s32 d[3];
  void *tail;
} Stream;
s32 libc_sprintf_reentrant(void *ctx, char *a, const char *fmt, ...)
{
  union {
    char frm[4];
    Stream s;
  } u;
  char *ap;
  s32 r;
  u.s.flags = 0x208;
  u.s.ptr = a;
  u.s.base = a;
  u.s.size = (s32)D_7FFFFFFF;
  u.s.size2 = (s32)D_7FFFFFFF;
  u.s.tail = ctx;
  ap = (u.frm + (((u32)D_00000060) & 0xFFFF)) + 8;
  r = libc_vfprintf_dispatch(&u.s, fmt, ap);
  *u.s.ptr = 0;
  return r;
}