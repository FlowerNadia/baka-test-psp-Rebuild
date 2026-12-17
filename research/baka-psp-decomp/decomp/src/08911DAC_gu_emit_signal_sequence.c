typedef struct {s32 a,b;u32 *cur;} Cmd;
static inline void emit(Cmd *c, u32 x) { *c->cur++ = x; }
void gu_emit_signal_sequence(Cmd *c, s32 mode, s32 arg) {
    u32 n = arg & 0xFFFF;
    switch (mode) {
    case 1: emit(c, n | 0x0E010000); emit(c, 0x0C000000); break;
    case 2: emit(c, n | 0x0E020000); emit(c, 0x0C000000); break;
    case 3: emit(c, n | 0x0E030000); emit(c, 0x0C000000); emit(c, 0x0F000000); emit(c, 0x0C000000); break;
    }
}
