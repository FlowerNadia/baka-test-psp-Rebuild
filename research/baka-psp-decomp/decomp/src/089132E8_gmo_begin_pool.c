typedef struct Block { struct Block *next; u16 used; u16 mask; void *end; void *data; } Block;
extern s32 gmo_end_pool(s32);
extern Block *(*D_08963038[])(s32);
extern Block *D_08AEA598[];
extern Block *D_08AEA5A4[];
Block *gmo_begin_pool(s32 type, void *size, s32 align)
{
  s32 mask = align - 1;
  s32 inv;
  Block *p;
  gmo_end_pool(type);
  if (size == 0) return 0;
  if (mask < 3 || (mask & align)) mask = 3;
  size = (u8 *)size + mask + 16;
  inv = ~mask;
  size = (void *)(((u32)size + mask) & inv);
  p = D_08963038[type]((s32)size);
  if (p == 0) return 0;
  p->used = 1;
  p->next = D_08AEA5A4[type];
  p->end = (u8 *)p + (s32)size;
  {
    union { u32 bits; Block *ptr; } start;
    start.ptr = p + 1;
    start.bits = (start.bits + mask) & inv;
    p->data = start.ptr;
  }
  p->mask = mask;
  D_08AEA5A4[type] = p;
  D_08AEA598[type] = p;
  return p;
}
