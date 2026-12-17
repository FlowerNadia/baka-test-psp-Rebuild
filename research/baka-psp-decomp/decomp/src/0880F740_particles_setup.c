typedef struct {
    u8 pad[0x38];
    u8 sub[8];
} Entry;

typedef struct {
    u8 count, mode;
    u16 zero;
    s32 a, b, c, d, e, f;
    u8 pad[4];
    Entry entries[96];
    u16 timer, value;
} Fx;

extern Fx D_089693C0;
extern void (*scene_api[])(void);
typedef struct {
    s32 (*unused[5])(void);
    void (*seed)(s32);
    s32 (*random)(s32);
    s32 (*pad[13])(void);
    s32 (*getSeed)(void);
} Rand;
extern Rand D_0893C00C;
extern void memset(void *, s32, s32);
extern void particle_init(void *, u16, s32, s32, s32);
extern void nested_counter_reset(void *, s32);

void particles_setup(u8 n, u8 mode, u16 a, u16 b, u16 c, u16 d, s32 e, s32 f) {
    s32 v, i;
    scene_api[7]();
    D_089693C0.count = n;
    D_089693C0.mode = mode;
    D_089693C0.zero = 0;
    D_089693C0.a = a;
    D_089693C0.b = b;
    D_089693C0.c = c;
    D_089693C0.d = d;
    D_089693C0.e = e;
    D_089693C0.f = f;
    D_089693C0.timer = 0;
    D_089693C0.value = 255;
    if (n) {
        memset(D_089693C0.entries, 0, 0x1800);
        if (n >= 96) {
            n = 95;
            D_089693C0.count = n;
        }
        D_0893C00C.seed(D_0893C00C.getSeed());
        v = 0;
        for (i = 0; i < n; i++) {
            particle_init(&D_089693C0.entries[i], i, v, 1, 1);
            v = (v + D_0893C00C.random(100)) & 65535;
            if (v >= 608) v = 0;
            nested_counter_reset(D_089693C0.entries[i].sub, 1);
        }
        scene_api[6]();
    }
}
