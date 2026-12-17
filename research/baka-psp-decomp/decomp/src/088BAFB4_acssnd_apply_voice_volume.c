typedef struct DispatchObj DispatchObj;
typedef struct DispatchVTable
{
  void (*pad0[12])(void);
  void (*setAll)(DispatchObj *, s32);
  void (*pad34)(void);
  void (*setOne)(DispatchObj *, s32, s32);
} DispatchVTable;
struct DispatchObj
{
  DispatchVTable *vt;
};
typedef struct DispatchInput
{
  DispatchObj *obj;
  s32 unused;
  void *source;
} DispatchInput;
typedef struct DispatchState
{
  char pad0[0x8c];
  s32 count;
  char pad90[12];
  s32 mode;
  char pada0[40];
  s32 *offsets;
  s32 bias;
} DispatchState;
extern s32 acsfdr_get_volume(void *);
void acssnd_apply_voice_volume(DispatchState *p, DispatchInput *in)
{
  s32 i;
  s32 vol;
  void *source = in->source;
  if (p->mode == 1)
  {
    i = 0;
    if (p->count > 0)
    {
      do
      {
        s32 *entry = (s32 *)(((u32)i << 2) + (u32)p->offsets);
        s32 base = acsfdr_get_volume(source);
        s32 sum1 = (*entry) + base;
        vol = sum1 + p->bias;
        in->obj->vt->setOne(in->obj, i, vol);
        ++i;
      }
      while (i < p->count);
    }
    return;
  }
  vol = acsfdr_get_volume(source) + p->bias;
  in->obj->vt->setAll(in->obj, vol);
  return;
}