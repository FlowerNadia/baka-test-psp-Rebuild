typedef struct
{
  u8 pad[0xb8];
  u8 state;
  u8 padb9[7];
  u8 *buffer;
  u8 id;
  u8 value;
} State803;
typedef struct
{
  u8 p[0x120];
  void *a;
  u8 p124[12];
  void *b;
  u8 p134[12];
  void *c;
} Tbl803;
extern State803 title_scene_state;
extern Tbl803 sprite_resource_table;
extern u8 *asset_shared_scratch;
extern void *(*game_heap_api[])(s32, s32);
extern s32 asset_group6_sector_offset(s32);
extern s32 title_pack_get_offset(u16);
extern s32 asset_load_group6_step(s32, void *);
extern s32 asset_decode_slice_step(void *, void *, u32);
extern void asset_reset_load_steps(void);
extern void texture_upload_palette(void *, void *);
extern void texture_upload_region(void *, void *);
extern void title_pick_variant(void);
extern void title_init_current_animation(void);
extern void title_bind_menu_controls(void);
s32 title_assets_ready(void)
{
  s32 state = title_scene_state.state;
  u8 *buffer;
  switch (state)
  {
    case 0:
      buffer = title_scene_state.buffer;
      if (!buffer)
    {
      title_scene_state.buffer = game_heap_api[1](asset_group6_sector_offset(0), 1);
      title_scene_state.state++;
    }
    else
    {
      title_scene_state.state = 2;
    }
      asset_reset_load_steps();
      break;

    case 1:
      buffer = title_scene_state.buffer;
      if (asset_load_group6_step(0, buffer))
    {
      u8 *base;
      u8 *secondBase;
      s32 offset;
      base = title_scene_state.buffer;
      offset = title_pack_get_offset(0);
      base += offset;
      texture_upload_palette(sprite_resource_table.c, base);
      secondBase = title_scene_state.buffer;
      offset = title_pack_get_offset(1);
      secondBase += offset;
      texture_upload_palette(sprite_resource_table.a, secondBase);
      title_scene_state.value = 255;
      title_pick_variant();
      title_scene_state.state++;
    }
      break;

    case 2:
      ;
      if (asset_decode_slice_step(title_scene_state.buffer + title_pack_get_offset(11), asset_shared_scratch, 0x8800))
    {
      texture_upload_region(sprite_resource_table.c, asset_shared_scratch);
      title_scene_state.state++;
    }
      break;

    case 3:
      buffer = title_scene_state.buffer;
      if (asset_decode_slice_step(buffer + title_pack_get_offset(12), asset_shared_scratch, 0xa000))
    {
      texture_upload_region(sprite_resource_table.a, asset_shared_scratch);
      title_scene_state.state++;
    }
      break;

    case 4:
      buffer = title_scene_state.buffer;
      if (asset_decode_slice_step(buffer + title_pack_get_offset((u16) (title_scene_state.id + 13)), asset_shared_scratch, 0x8000))
    {
      texture_upload_region(sprite_resource_table.b, asset_shared_scratch);
      title_scene_state.state++;
    }
      break;

    default:
      title_init_current_animation();
      title_bind_menu_controls();
      title_scene_state.state = 0;
      return 1;

  }

  return 0;
}
