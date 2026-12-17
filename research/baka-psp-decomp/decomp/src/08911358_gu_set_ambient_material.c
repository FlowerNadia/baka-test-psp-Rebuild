typedef struct { char pad[8]; u32 *commands; } GuState;
extern GuState *D_08AE9C88;
static inline void emit(s32 cmd, u32 value)
{
    u32 *p = D_08AE9C88->commands;
    *p++ = ((u32)cmd << 24) | value;
    D_08AE9C88->commands = p;
}
void gu_set_ambient_material(u32 a)
{
    emit(0x55, a & 0xFFFFFF);
    emit(0x58, a >> 24);
}
