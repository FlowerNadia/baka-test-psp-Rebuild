typedef struct K6
{
  u32 flags;
  s32 count;
  s32 keys;
  s32 pad;
  f32 data[1];
} K6;
extern s8 gmo_float_curve_steps[];
extern const f32 D_08956EB8;
extern const f32 D_08956EBC;
extern s32 gmo_sample_half_curve(void *, f32, f32 *);
extern f32 gmo_remap_curve_time(s32, f32, f32, f32);
extern f32 gmo_solve_bezier_time(f32, f32, f32, f32, f32);
extern void quat_slerp(f32 *, f32 *, f32 *, f32);
s32 gmo_sample_animation_curve(void *arg, f32 *out, f32 x)
{
  K6 *k;
  u32 kind;
  s32 stride;
  s32 n;
  s32 hi;
  s32 lo;
  s32 step;
  f32 *data;
  f32 *b;
  f32 *a;
  f32 tb;
  f32 ta;
  f32 t;
  if ((*((s16 *) arg)) >= 0)
    k = (K6 *) (((char *) arg) + ((u16 *) arg)[1]);
  else
    k = (K6 *) (((char *) arg) + 8);
  if (k->flags & 128)
    return gmo_sample_half_curve(arg, x, out);
  kind = k->flags & 15;
  step = gmo_float_curve_steps[kind];
  n = k->count;
  hi = k->keys - 1;
  data = k->data;
  lo = 0;
  stride = (step * n) + 1;
  if (k->flags & 0xff00)
    x = gmo_remap_curve_time(k->flags & 0xff00, x, data[0], data[stride * hi]);
  if (hi >= 2)
  {
    do
    {
      s32 mid = (hi + lo) / 2;
      if (x < data[stride * mid])
        hi = mid;
      else
        lo = mid;
    }
    while ((hi - lo) >= 2);
  }
  a = data + (stride * lo);
  ta = *(a++);
  b = data + (stride * hi);
  tb = *(b++);
  t = tb - ta;
  if (t != 0.0f)
    t = (x - ta) / t;
  if (t <= 0.0f)
    kind = 0;
  else if (D_08956EB8 <= t)
  {
    kind = 0;
    a = b;
  }
  switch (kind)
  {
    case 0:
    {
      s32 j = n;
      if (j > 0)
      {
        do
        {
          *(out++) = *a;
          a += step;
        }
        while (--j);
      }
      break;
    }
    case 1:
    {
      s32 j = n;
      if (j > 0)
      {
        do
        {
          f32 f = *(a++);
          *(out++) = (((*(b++)) - f) * t) + f;
        }
        while (--j);
      }
      break;
    }
    case 2:
    {
      f32 t2 = t * t;
      f32 u = D_08956EB8 - t;
      f32 u2 = u * u;
      f32 v = (t2 * u) * D_08956EBC;
      f32 w = (u2 * t) * D_08956EBC;
      f32 q = (t2 * t) + v;
      f32 r = (u2 * u) + w;
      s32 j;
      if (n > 0)
      {
        j = n;
        do
        {
          *(out++) = (((a[0] * r) + (a[2] * w)) + (b[1] * v)) + (b[0] * q);
          a += 3;
          b += 3;
        }
        while (--j);
      }
      break;
    }
    case 3:
    {
      s32 j;
      if (n > 0)
      {
        j = n;
        do
        {
          f32 t0 = gmo_solve_bezier_time(ta, ta + a[3], tb + b[1], tb, x);
          f32 u = D_08956EB8 - t0;
          f32 t2 = t0 * t0;
          f32 u2 = u * u;
          f32 v = (t2 * u) * D_08956EBC;
          f32 w = (u2 * t0) * D_08956EBC;
          f32 q = (t2 * t0) + v;
          f32 r = (u2 * u) + w;
          *(out++) = (((a[0] * r) + (a[4] * w)) + (b[2] * v)) + (b[0] * q);
          a += 5;
          b += 5;
        }
        while (--j);
      }
      break;
    }
    case 4:
      quat_slerp(out, a, b, t);
      break;
  }
  return (*k).count;
}