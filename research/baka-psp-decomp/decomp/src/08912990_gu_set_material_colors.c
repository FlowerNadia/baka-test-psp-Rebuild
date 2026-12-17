typedef struct { u32 a, b; u32 *commands; } Gu;
static inline void emit(Gu *g, u32 cmd, u32 val) {
    u32 *p = g->commands;
    *p++ = (cmd << 24) | val;
    g->commands = p;
}
void gu_set_material_colors(Gu *g, u32 a, u32 b, u32 c, u32 d) {
    emit(g, 0x54, a & 0xFFFFFF);
    emit(g, 0x56, c & 0xFFFFFF);
    emit(g, 0x55, b & 0xFFFFFF);
    emit(g, 0x58, b >> 24);
    emit(g, 0x57, d & 0xFFFFFF);
}