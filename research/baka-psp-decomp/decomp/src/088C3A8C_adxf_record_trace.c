typedef struct {
  s8 a;
  s8 b;
  u16 serial;
  s32 c;
  s32 d;
  s32 e;
} Rec;
extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
void adxf_record_trace(s32 a, s32 b, s32 c, s32 d, s32 e)
{
  s32 v = D_08B23A90;
  Rec *p;
  v = v % 16;
  p = &D_08B23970[v];
  D_08B23A90 = v;
  if (b == 0) {
    D_08B23A70[a]++;
  }
  p->a = a;
  p->b = b;
  p->serial = D_08B23A70[a];
  p->c = c;
  p->d = d;
  p->e = e;
  D_08B23A90++;
}