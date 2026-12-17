typedef struct {
    u8 f0, f1, f2, f3, count, f5, f6, f7, f8, f9, fA, fB;
    u8 pad[8];
    u8 ids[4], indices[4], flags[4];
    u16 values[4];
    s32 a, b;
} MenuState;
extern MenuState D_0896ABFC;
typedef union { u8 b[3584]; u16 h[1792]; } Game;
typedef union { u8 b[112]; u16 h[56]; } Info;
extern Game scenario_session;
extern Info game_runtime_flags;
extern u8 D_002BE000[];
extern s32 (*game_heap_api[])(void *, s32);
void memset(void *, s32, s32);
void slots_init_with_bank_base(s32, s32, s32, s32);
u8 party_count_valid(void *);
void particles_setup(s32, s32, s32, s32, s32, s32, s32, s32);

void scene_22_enter(void) {
    s32 t, i, j;
    u8 id;
    s32 first, mode;

    memset(&D_0896ABFC, 0, 48);
    D_0896ABFC.f2 = 0;
    D_0896ABFC.f1 = 0;
    t = game_heap_api[1](D_002BE000, 1);
    D_0896ABFC.a = t;
    D_0896ABFC.b = t;
    slots_init_with_bank_base(17, 0, t, 1);
    D_0896ABFC.count = party_count_valid(scenario_session.b + 0xD9C);
    D_0896ABFC.f9 = game_runtime_flags.b[0x54];
    D_0896ABFC.f8 = scenario_session.b[0xDA3];
    D_0896ABFC.fA = scenario_session.h[0xDA0 / 2] + 1;
    for (i = 0; i < D_0896ABFC.count; i++) {
        D_0896ABFC.flags[i] = game_runtime_flags.b[0x5C + i];
        D_0896ABFC.values[i] = game_runtime_flags.h[0x60 / 2 + i];
        id = game_runtime_flags.b[0x58 + i];
        D_0896ABFC.ids[i] = id;
        for (j = 0; j < D_0896ABFC.count; j++) {
            if (id == scenario_session.b[0xD9C + j]) {
                D_0896ABFC.indices[i] = j;
                break;
            }
        }
    }
    first = D_0896ABFC.ids[0];
    mode = *(u8 *)((u8 *)&scenario_session + 0x2E);
    D_0896ABFC.fB = (first == scenario_session.b[0xD9C + scenario_session.b[0x841]]);
    if (mode) {
        D_0896ABFC.f6 = 1;
        D_0896ABFC.f7 = 0;
    } else {
        D_0896ABFC.f6 = 0;
        D_0896ABFC.f7 = (scenario_session.b[12] - 5) / 3 + 1;
    }
    if (D_0896ABFC.fB) {
        particles_setup(64, 2, 16, 16, 226, 108, 18, 5);
    }
}