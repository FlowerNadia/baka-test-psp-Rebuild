extern s32 libc_default_reent;
extern char D_00000070[];
extern s32 libc_cstring_length(char *);
extern void libc_string_read_eof(void);
extern void libc_vfscanf(void *, const char *, char *);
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
  s32 tail;
} Stream;
void libc_sscanf(char *a, const char *fmt, ...)
{
  union {
    char frm[4];
    Stream s;
  } u;
  char *ap;
  u.s.flags = 4;
  u.s.ptr = a;
  u.s.base = a;
  u.s.cnt = libc_cstring_length(a);
  u.s.size2 = u.s.cnt;
  u.s.cb = libc_string_read_eof;
  u.s.zero34 = 0;
  u.s.zero48 = 0;
  u.s.tail = libc_default_reent;
  ap = (u.frm + (((u32)D_00000070) & 0xFFFF)) + 4;
  libc_vfscanf(&u.s, fmt, ap);
}
