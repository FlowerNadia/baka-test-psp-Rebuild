typedef struct { u32 x[2]; u32 *commands; } GU;
extern GU *D_08AE9C88;
static inline void emit(u32 cmd,u32 v){u32 *p=D_08AE9C88->commands; *p++=(cmd<<24)|v;D_08AE9C88->commands=p;}
void sceGuPixelMask(u32 a){emit(0xE8,a&0xFFFFFF);emit(0xE9,a>>24);}