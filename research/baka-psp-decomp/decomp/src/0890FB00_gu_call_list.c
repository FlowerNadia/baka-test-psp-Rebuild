typedef struct {
    u32 a, b;
    u32 *commands;
} Gu;

typedef struct {
    s32 pad[4];
    s32 mode;
    s32 pad2[13];
    Gu *ctx;
} GS;

extern GS D_08AE9C40;
extern s32 gu_update_list_stall(void);

static inline void put(u32 cmd, u32 val) {
    Gu *g = D_08AE9C40.ctx;
    *g->commands++ = (cmd << 24) | val;
}

s32 gu_call_list(u32 a) {
    s32 r;
    switch(D_08AE9C40.mode){
    case 1:
        put(0x0E, __builtin_allegrex_ext(a,16,12)|0x110000);
        put(0x0C,a&0xFFFF);
        break;
    default:
        put(0x10,__builtin_allegrex_ext(a,24,4)<<16);
        a=__builtin_allegrex_ins(a,0,24,8);
        put(0x0A,a);
        break;
    }
    r = gu_update_list_stall();
    return r < 0 ? r : 0;
}
