typedef struct
{
  u16 magic;
  u16 pad;
  u32 size;
  u16 reserved1;
  u16 reserved2;
  s32 offset;
  u32 infoSize;
  s32 width;
  s32 height;
  u16 planes;
  u16 bpp;
  u32 compression;
  u32 sizeImage;
  u32 xppm;
  u32 yppm;
  u32 colors;
  u32 important;
} Bmp82;
typedef struct
{
  u8 pad[0xc];
  struct
  {
    u8 pad[4];
    u16 value;
  } *texture;
} Image82;
extern void gim_texture_clear_resources(void);
extern u8 *bmp_parse_header(u8 *, void *);
extern void image_allocate_palette(Image82 *, s32, s32, s32, s32, s32);
extern s32 func_089282E0(Image82 *, s32, s32);
extern void func_0892A540(s32, u8 *, s32, s32, s32);
extern void image_allocate_pixels(Image82 *, s32, s32, s32, s32, s32, s32);
extern s32 gim_image_get_level_data(Image82 *, s32, s32);
extern void func_0892A230(s32, u8 *, s32, s32);
extern void bmp_decode_rle4(s32, u8 *, s32, s32);
extern void func_0892A2CC(s32, u8 *, s32, s32);
s32 image_load_bmp(Image82 *image, u8 *data)
{
    Bmp82 h;
    s32 n, width, height, absHeight, dst;
    u8 *pixels;
    s32 result;
    if (!image) { result = 0; goto end; }
    gim_texture_clear_resources();
    bmp_parse_header(data, &h);
    n = (h.offset - 54) / 4;
    if (n > 0 && (s16)h.bpp < 16) {
        image_allocate_palette(image, 3, (n < 17) ? 16 : 256, 1, 1, 0);
        {
            s32 pal = func_089282E0(image, 0, 0);
            if (!pal) { result = 0; goto end; }
            func_0892A540(pal, data + 54, n, 1, 255);
        }
    }
    height = h.height;
    width = h.width;
    pixels = data + h.offset;
    absHeight = height;
    if (absHeight < 0) absHeight = -absHeight;
    switch ((s16)h.bpp) {
    case 4:
        image_allocate_pixels(image, 4, width, absHeight, 1, 1, 0);
        dst = gim_image_get_level_data(image, 0, 0);
        if (!dst) { result = 0; goto end; }
        result = dst;
        if (h.compression == 0) func_0892A230(result, pixels, width, height);
        else bmp_decode_rle4(result, pixels, width, height);
        break;
    case 8:
        image_allocate_pixels(image, 5, width, absHeight, 1, 1, 0);
        dst = gim_image_get_level_data(image, 0, 0);
        if (!dst) { result = 0; goto end; }
        if (h.compression == 0) func_0892A2CC(dst, pixels, width, height);
        else func_0892A7E0(dst, pixels, width, height);
        break;
    case 16:
        image_allocate_pixels(image, 1, width, absHeight, 1, 1, 0);
        dst = gim_image_get_level_data(image, 0, 0);
        if (!dst) { result = 0; goto end; }
        if (h.compression == 0) bmp_convert_rgb555_rows(dst, pixels, width, height);
        else {
            image->texture->value = 0;
            bmp_convert_rgb565_rows(dst, pixels, width, height);
        }
        break;
    case 24:
        image_allocate_pixels(image, 3, width, absHeight, 1, 1, 0);
        {
            s32 p = gim_image_get_level_data(image, 0, 0);
            if (!p) { result = 0; goto end; }
            bmp_convert_bgr24_rows(p, pixels, width, height);
        }
        break;
    case 32:
        image_allocate_pixels(image, 3, width, absHeight, 1, 1, 0);
        {
            s32 p = gim_image_get_level_data(image, 0, 0);
            if (!p) { result = 0; goto end; }
            func_0892A540(p, pixels, width, height, 0);
        }
        break;
    default:
        result = 0;
        goto end;
    }
    sceKernelDcacheWritebackAll();
    result = 1;
end:
    return result;
}
