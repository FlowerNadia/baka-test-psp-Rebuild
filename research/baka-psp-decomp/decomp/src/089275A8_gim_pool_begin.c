/* identical to gmo_begin_pool (matched), with its names changed by decompdecomp */
typedef struct Block { struct Block *next; u16 used; u16 mask; void *end; void *data; } Block;
extern s32 gim_pool_end(s32);
extern Block *(*D_08963050[])(s32);
extern Block *D_08AEBA28[];
extern Block *D_08AEBA34[];
Block *gim_pool_begin(s32 type, void *size, s32 align)
{
  s32 mask = align - 1;
  s32 inv;
  Block *p;
  gim_pool_end(type);
  if (size == 0) return 0;
  if (mask < 3 || (mask & align)) mask = 3;
  size = (u8 *)size + mask + 16;
  inv = ~mask;
  size = (void *)(((u32)size + mask) & inv);
  p = D_08963050[type]((s32)size);
  if (p == 0) return 0;
  p->used = 1;
  p->next = D_08AEBA34[type];
  p->end = (u8 *)p + (s32)size;
  {
    union { u32 bits; Block *ptr; } start;
    start.ptr = p + 1;
    start.bits = (start.bits + mask) & inv;
    p->data = start.ptr;
  }
  p->mask = mask;
  D_08AEBA34[type] = p;
  D_08AEBA28[type] = p;
  return p;
}
