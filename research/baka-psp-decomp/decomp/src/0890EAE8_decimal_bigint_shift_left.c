typedef struct Big3
{
  struct Big3 *next;
  s32 k;
  s32 maxw;
  s32 sign;
  s32 wds;
  u32 x[1];
} Big3;
typedef struct
{
  u8 pad[0x4C];
  Big3 **heads;
} Reent;
extern Big3 *decimal_bigint_alloc(Reent *, s32);
void decimal_bigint_free(Reent*p,Big3*e){if(e){s32 n=e->k;e->next=p->heads[n];p->heads[n]=e;}}
Big3 *decimal_bigint_shift_left(Reent *ctx, Big3 *b, s32 shift)
{
  s32 i;
  s32 new_var;
  s32 k;
  s32 n;
  s32 count;
  Big3 *r;
  u32 *src;
  u32 *dst;
  u32 *end;
  u32 carry;
  s32 sv[5];
  n = shift >> 5;
  k = b->k;
  count = (n + b->wds) + 1;
  for (i = b->maxw; count > i; i <<= 1)
  {
    k++;
  }

  sv[4] = (s32) ctx;
  sv[3] = (s32) b;
  new_var = n;
  sv[2] = new_var;
  sv[1] = count;
  sv[0] = shift;
  r = decimal_bigint_alloc(ctx, k);
  {
    s32 cnt2;
    n = sv[2];
    shift = sv[0];
    i = 0;
    dst = r->x;
    cnt2 = sv[1];
    b = (Big3 *) sv[3];
    ctx = (Reent *) sv[4];
    for (; i < n; i++)
    {
      *(dst++) = 0;
    }

    src = b->x;
    end = src + b->wds;
    if (shift &= 31)
    {
      k = 32 - shift;
      carry = 0;
      do
      {
        *(dst++) = ((*src) << shift) | carry;
        carry = (*(src++)) >> k;
      }
      while (src < end);
      if ((*dst = carry) != 0)
      {
        ++cnt2;
      }
    }
    else
    {
      do
      {
        *(dst++) = *(src++);
      }
      while (src < end);
    }
    r->wds = cnt2 - 1;
    decimal_bigint_free(ctx, b);
    return r;
  }
}
