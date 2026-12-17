typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 index;
    u8 fA;
    u8 fB;
    u16 id;
    u8 padE[0x16];
    u16 f24;
    u8 pad26[8];
    u8 f2e;
    u8 f2f;
    u8 ids[2];
    u8 pad32[2];
    s32 timer;
    u8 pad38[0x14];
    u8 f4c;
    u8 f4d;
    u8 f4e;
    u8 pad4f[3];
    u8 arr52[2];
    u8 f54;
    u8 f55;
    u8 pad56[0xA];
    f64 vals[2];
    u8 pad70[0x10];
} Slot;

typedef struct {
    Slot slot[7];
    u8 pad380[0x38];
    u8 f3b8;
} State;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    s16 (*fC)(void);
} Callbacks;

extern State D_0896AC30;
extern Callbacks fade_api;

extern s32 slot_can_reuse_image(u8, u16, u8);
extern u8 slot_matches_current_ref_tag(u8, u16);
extern void slot_anim_reset_counters(u8, u8);
extern void slot_set_anim_mode(u8, u8);
extern u16 slot_record_character_id(u8, u16);

s32 slot_step_image_transition(u8 a, u16 b, s32 c) {
    switch (D_0896AC30.slot[a].fA) {
    case 0:
        if (D_0896AC30.slot[a].timer > 0) {
            if (b == 0xFFFF) {
                D_0896AC30.slot[a].timer -= c;
            } else {
                D_0896AC30.slot[a].timer = 0;
            }
            if (D_0896AC30.slot[a].id == 0xFFFF || fade_api.fC() != 0 || D_0896AC30.slot[a].timer < 0) {
                D_0896AC30.slot[a].timer = 0;
            }
            D_0896AC30.slot[a].f4c = 1;
            break;
        } else if (D_0896AC30.slot[a].timer == 0) {
            if (b == 0xFFFF) {
                D_0896AC30.slot[a].f4e = 0;
                return 1;
            }
            if (D_0896AC30.slot[a].f8 >= 2 && D_0896AC30.slot[a].f4c == 0) {
                if (slot_can_reuse_image(a, b, 1) != 0) {
                    D_0896AC30.slot[a].f4d = 1;
                    D_0896AC30.slot[a].timer = 0x100;
                    D_0896AC30.slot[a].fA = 1;
                    D_0896AC30.slot[a].f4e = 0;
                    return 1;
                }
                D_0896AC30.slot[a].index ^= 1;
                D_0896AC30.slot[a].timer -= c;
                D_0896AC30.slot[a].f2e = slot_matches_current_ref_tag(a, b);
                if (D_0896AC30.f3b8 == 1) {
                    u8 idx = D_0896AC30.slot[a].index;
                    s32 other = idx ^ 1;
                    D_0896AC30.slot[a].arr52[idx] = D_0896AC30.slot[a].arr52[other];
                    D_0896AC30.slot[a].vals[idx] = D_0896AC30.slot[a].vals[other];
                } else {
                    slot_anim_reset_counters(a, 1);
                    slot_set_anim_mode(a, D_0896AC30.slot[a].f55);
                }
                D_0896AC30.slot[a].ids[D_0896AC30.slot[a].index] = slot_record_character_id(a, D_0896AC30.slot[a].f24);
                if (fade_api.fC() != 0 || c == 0x100 || (D_0896AC30.slot[a].f4e == 0 && D_0896AC30.slot[a].f2e != 0 && a != 1)) {
                    D_0896AC30.slot[a].f4e = 0;
                    return 1;
                }
            }
            if (D_0896AC30.slot[a].f4c != 0) {
                D_0896AC30.slot[a].f4c--;
            }
            break;
        } else {
            D_0896AC30.slot[a].timer -= c;
            D_0896AC30.slot[a].f4d = 1;
            if (D_0896AC30.slot[a].timer >= -0xFF) {
                break;
            }
            D_0896AC30.slot[a].timer = 0x100;
            D_0896AC30.slot[a].fA = 1;
            D_0896AC30.slot[a].f4e = 0;
        }
    default:
        if (D_0896AC30.slot[a].fB == 0) {
            return 1;
        }
        break;
    }
    return 0;
}
