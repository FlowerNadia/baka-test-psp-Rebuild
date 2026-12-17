typedef struct {u32 a,b;u32 *commands;} Gu;
extern Gu *D_08AE9C88;
static inline void emit(u32 c,u32 v){u32*p=D_08AE9C88->commands;*p++=(c<<24)|v;D_08AE9C88->commands=p;}
void sceGuDrawBuffer(u32 a,u32 b,u32 c){
    u32 *p;
    u32 high;
    emit(0xd2, a);
    high = __builtin_allegrex_ext(b, 24, 4) << 16;
    high |= 0x9d000000;
    b = __builtin_allegrex_ins(b, 0, 24, 8);
    p = D_08AE9C88->commands;
    p[0] = high | c;
    p[1] = b | 0x9c000000;
    D_08AE9C88->commands = p + 2;
}