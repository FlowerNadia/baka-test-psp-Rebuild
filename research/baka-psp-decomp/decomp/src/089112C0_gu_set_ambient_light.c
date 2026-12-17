typedef struct { char pad[8]; u32 *commands; } GuState;
extern GuState *D_08AE9C88;
static inline void emit(s32 cmd, u32 value)
{
    u32 *p = D_08AE9C88->commands;
    *p++ = ((u32)cmd << 24) | value;
    D_08AE9C88->commands = p;
}
void gu_set_ambient_light(u32 a)
{
    emit(0x5C, a & 0xFFFFFF);
    emit(0x5D, a >> 24);
}