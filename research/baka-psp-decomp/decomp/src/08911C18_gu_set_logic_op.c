typedef struct GuList8 { u32 *start; u32 pad; u32 *current; } GuList8;
extern GuList8 *D_08AE9C88;
static inline void sendCommandi(int cmd, int argument)
{
    *(D_08AE9C88->current++) = (cmd << 24) | (argument & 0xffffff);
}
void gu_set_logic_op(int op)
{
    sendCommandi(230, op & 0x0f);
}
