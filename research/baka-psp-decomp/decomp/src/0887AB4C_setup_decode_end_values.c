typedef struct {
    u8 pad[0x610];
    u8 digits1[2];
    u8 p612[2];
    u8 b614;
    u8 p615;
    u8 b616;
    u8 p617[5];
    u16 n61c;
    u16 n61e;
    u8 digits2[2];
} NumState;
extern NumState setup_scene_state;

void setup_decode_end_values(void) {
    u32 sum;
    s32 i;
    s32 m;
    u8 v;

    sum = 0;
    i = 0;
    m = 1;
    while (i < 2) {
        sum += setup_scene_state.digits2[i] * m;
        i++;
        m *= 10;
    }
    setup_scene_state.n61c = sum;
    v = 255;
    if (sum < 256) {
        v = sum;
    }
    setup_scene_state.b616 = v;
    if (sum >= 255) {
        setup_scene_state.b616 = 255;
    }

    sum = 0;
    i = 0;
    m = 1;
    while (i < 2) {
        sum += setup_scene_state.digits1[i] * m;
        i++;
        m *= 10;
    }
    setup_scene_state.n61e = sum;
    v = 255;
    if (sum < 256) {
        v = sum;
    }
    setup_scene_state.b614 = v;
}