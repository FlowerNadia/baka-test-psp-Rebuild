#define r local.rect
typedef union { struct { u16 w; u16 h; u16 w2; u16 h2; }; u32 words[2]; } RectC12;
typedef struct { s32 tex; u8 c[3]; u8 alpha; s16 x; s16 y; s32 z; } SpriteC12;
extern SpriteC12 ui_tile_wipe_sprite;
extern s32 D_0895C220[2];
extern void draw_textured_tile(SpriteC12 *, RectC12 *, u8, u8);
unsigned int ui_tile_wipe_step(s16 x, s16 y, s32 tex, RectC12 *in, u16 end, u8 step, u8 mode)
{
  struct { u32 reserved[2]; RectC12 rect; } local;
  s32 pos, start;
  u16 stop;
  u16 total;
  f32 rate;
  r = *in;
  switch (mode)
  {
    case 0:
      total = r.w;
      r.w = (r.w2 = D_0895C220[1]);
      ui_tile_wipe_sprite.tex = tex;
      ui_tile_wipe_sprite.x = x;
      ui_tile_wipe_sprite.y = y;
      draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      ui_tile_wipe_sprite.tex += D_0895C220[1];
      start = (u16) (x + D_0895C220[1]);
      r.w = (r.w2 = 1);
      rate = 255.0f / (end - start);
      for (pos = start; pos < end; pos++) {
        u8 a = (s32) (255.0f - (rate * (pos - start)));
        ui_tile_wipe_sprite.x = pos;
        ui_tile_wipe_sprite.alpha = a;
        draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      }
      break;
    case 1:
      total = r.w;
      stop = total - D_0895C220[1];
      r.w = (r.w2 = D_0895C220[1]);
      ui_tile_wipe_sprite.tex = tex + stop;
      start = x + stop;
      ui_tile_wipe_sprite.x = start;
      ui_tile_wipe_sprite.y = y;
      draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      ui_tile_wipe_sprite.tex--;
      start = (u16) start;
      r.w = (r.w2 = 1);
      rate = 255.0f / (start - end);
      for (pos = end; pos < start; pos++) {
        u8 a = (s32) (rate * (pos - end));
        ui_tile_wipe_sprite.x = pos;
        ui_tile_wipe_sprite.alpha = a;
        draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      }
      break;
    case 2:
      total = r.h;
      r.h2 = (r.h = D_0895C220[1]);
      ui_tile_wipe_sprite.tex = tex;
      ui_tile_wipe_sprite.x = x;
      ui_tile_wipe_sprite.y = y;
      draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      ui_tile_wipe_sprite.tex += D_0895C220[1] << 16;
      r.h2 = (r.h = 1);
      start = (u16) (y + D_0895C220[1]);
      rate = 255.0f / (end - start);
      for (pos = start; pos < end; pos++) {
        u8 a = (s32) (255.0f - (rate * (pos - start)));
        ui_tile_wipe_sprite.y = pos;
        ui_tile_wipe_sprite.alpha = a;
        draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      }
      break;
    case 3:
      total = r.h;
      stop = total - D_0895C220[1];
      r.h2 = (r.h = D_0895C220[1]);
      ui_tile_wipe_sprite.tex = tex + (stop << 16);
      ui_tile_wipe_sprite.x = x;
      start = y + stop;
      ui_tile_wipe_sprite.y = start;
      draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      ui_tile_wipe_sprite.tex -= 0x10000;
      start = (u16) start;
      r.h2 = (r.h = 1);
      rate = 255.0f / (start - end);
      for (pos = end; pos < start; pos++) {
        u8 a = (s32) (rate * (pos - end));
        ui_tile_wipe_sprite.y = pos;
        ui_tile_wipe_sprite.alpha = a;
        draw_textured_tile(&ui_tile_wipe_sprite, &r, 0, 0);
      }
      break;
    default:
      D_0895C220[1] = 1;
      return 1;
  }
  ui_tile_wipe_sprite.alpha = 255;
  D_0895C220[1] += step;
  if (total < D_0895C220[1]) {
    D_0895C220[1] = 1;
    return 1;
  }
  return 0;
}