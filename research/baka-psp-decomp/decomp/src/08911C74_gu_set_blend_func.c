typedef struct { u32 a, b; u32 *commands; } Gu;
extern Gu *D_08AE9C88;

static inline void emit(u32 cmd, u32 val) {
    u32 *p = D_08AE9C88->commands;
    *p++ = (cmd << 24) | val;
    D_08AE9C88->commands = p;
}

void gu_set_blend_func(s32 a, s32 b, s32 c, u32 d, u32 e) {
    emit(0xDF, (a << 8) | (c << 4) | b);
    d &= 0xFFFFFF;
    e &= 0xFFFFFF;
    emit(0xE0, d);
    emit(0xE1, e);
}
