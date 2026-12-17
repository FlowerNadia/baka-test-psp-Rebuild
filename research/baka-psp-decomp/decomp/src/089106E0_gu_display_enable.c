#define F(o) (*(u32*)((u8*)&D_08AE9C40+(o)))
typedef struct
{
  u32 x[2];
  u32 *cmd;
  u32 pad[36];
  u32 mode;
  u32 fb0;
  u32 fb1;
  u32 rest[21];
} GC;
typedef struct
{
  u32 x0;
  u32 x4;
  u32 state;
  u32 xC;
  u32 x10;
  u32 base;
  u32 x18;
  u32 x1C;
  u32 x20;
  u32 format;
  u32 stride;
  u32 x2C;
  u32 offset;
  u32 address;
  u32 bufferwidth;
  u32 fb0;
  u32 fb1;
  u32 x44;
  GC *ctx;
} GS;
extern GS D_08AE9C40;
extern void (*D_08AEA184)(void);
extern void gu_configure_display_buffers(u32, u32, u32, u32, u32);
extern s32 sceDisplaySetFrameBuf(u32, u32, u32, u32);
s32 gu_display_enable(int a)
{
  s32 old;
  if (a == 0)
  {
    sceDisplaySetFrameBuf(0, 0, D_08AE9C40.format, 1);
  }
  else
  {
    sceDisplaySetFrameBuf(D_08AE9C40.base + D_08AE9C40.offset, D_08AE9C40.stride, D_08AE9C40.format, 1);
  }
  old = D_08AE9C40.state;
  D_08AE9C40.state = a;
  return old;
}

void gu_set_display_buffer(u32 a, u32 b, u32 c, u32 d);
inline static u32 clear(u32 x)
{
  return __builtin_allegrex_ext(x, 0, 24);
}

void gu_set_disp_buffer_fb(u32 a, u32 b, u32 c);
void sceGuDepthBuffer(u32 a, u32 b);
