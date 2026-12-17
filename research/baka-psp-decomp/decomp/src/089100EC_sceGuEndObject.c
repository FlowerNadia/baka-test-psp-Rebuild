typedef struct{u32 *start;u32 pad4;u32 *current;s32 padc;s32 depth;u32 *stack[1];} GuState;
typedef struct{char pad[0xc];s32 direct;char pad10[8];s32 id;char pad1c[0x2c];GuState*state;} GuGlobal;
extern GuGlobal D_08AE9C40;extern s32 sceGeListUpdateStallAddr(s32,void*);
static inline void sendCommandi(s32 cmd, s32 arg){ *(D_08AE9C40.state->current++) = (cmd<<24)|arg; }
s32 sceGuEndObject(void){
  GuState *l = D_08AE9C40.state;
  u32 *current;
  s32 n = l->depth - 1;
  if (n < 0) return 0x80000025;
  current = l->current;
  l->current = l->stack[n];
  l->depth = n;
  sendCommandi(16, ((((u32)current) >> 24) & 15) << 16);
  sendCommandi(9, ((u32)current) & 0xffffff);
  l->current = current;
  if (!D_08AE9C40.direct) {
    s32 r = sceGeListUpdateStallAddr(D_08AE9C40.id, current);
    if (r < 0) return r;
  }
  return 0;
}