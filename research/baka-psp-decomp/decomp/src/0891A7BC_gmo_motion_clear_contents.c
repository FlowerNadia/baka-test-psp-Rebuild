s32 gim_texture_is_animated(s32);
void gmo_motion_clear_contents(void *);
void gmo_clear_owner_links(void *);
void gmo_free_pool0(void *);
s32 gmo_texture_is_animated(s32 *p);
void gmo_motion_release(s32 *p);
void gmo_motion_clear_contents(void *v)
{
  s32 *p = v;
  u16 *new_var;
  if (p)
  {
    u16 *r = (u16 *) p[4];
    new_var = r;
    if (new_var)
    {
      if ((--(*r)) == 0)
      {
        gmo_free_pool0(r);
      }
      p[4] = 0;
    }
    gmo_free_pool0((void *) p[7]);
    gmo_free_pool0((void *) p[8]);
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
  }
}

typedef struct
{
  f32 x;
  f32 y;
  f32 z;
  f32 w;
} V4;
typedef struct
{
  f32 m0;
  f32 m1;
  f32 m2;
  f32 m3;
  f32 m4;
  f32 m5;
  f32 m6;
  f32 m7;
  f32 m8;
  f32 m9;
  f32 m10;
  f32 m11;
  f32 m12;
  f32 m13;
  f32 m14;
  f32 m15;
} M4;
extern f32 D_08956E88;
M4 *gmo_mat4_from_quaternion(M4 *a, const V4 *q);
