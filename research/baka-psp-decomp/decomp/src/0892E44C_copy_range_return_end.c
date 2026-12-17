extern s32 libc_move_overlapping_bytes(s32, s32, s32);
extern s32 range_copy_zero_tag(void);
typedef struct
{
  s32 x[4];
  u8 *cur;
  u8 * volatile start;
  u8 *end;
  u8 **node;
  u8 **map;
  u32 cap;
} Deque;
extern void deque_reallocate_map(Deque *, s32, s32);
extern void *(*game_heap_api[])(s32, s32);
s32 return_s8_zero_92e434(void);
s32 copy_range_return_end(s32 a, s32 b, s32 c)
{
  s32 n;
  if (b == (n = a))
  {
    n = c;
  }
  else
  {
    n = b - a;
    n = libc_move_overlapping_bytes(c, a, n) + n;
  }
  return n;
}

s32 copy_range_return_end_tagged(s32 a, s32 b, s32 c);
void byte_deque_push_back_grow(Deque *p, u8 *q);
