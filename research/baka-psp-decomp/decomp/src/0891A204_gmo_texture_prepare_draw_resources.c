typedef struct
{
  u8 pad[0x10];
  void *p10;
} Obj_0891A204;
extern s32 gim_texture_prepare_draw_data(void *, u32);
s32 gmo_texture_prepare_draw_resources(Obj_0891A204 *arg0, u32 arg1)
{
  void *new_var;
  u32 flags = __builtin_allegrex_ext(arg1, 1, 1);
  if (arg1 & 8)
  {
    flags |= 2;
  }
  if (!arg0)
  {
    return 0;
  }
  new_var = arg0->p10;
  return gim_texture_prepare_draw_data(new_var, flags);
}
