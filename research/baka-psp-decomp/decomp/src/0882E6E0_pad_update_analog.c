typedef struct {
    f32 x, y;
} VecE6;

typedef struct {
    u8 pad0[0xC];
    s16 outX, outY;
    u8 pad1[0x10];
    s16 oldX, oldY;
    f32 dx, dy;
    u8 pad2[0x8];
    u8 x, y;
    u8 pad3[0x8C - 0x36];
} PadE6;

typedef struct {
    u32 head;
    PadE6 pad[1];
} PadTableE6;

typedef struct {
    u8 pad[0xC];
    s16 x, y;
} OutE6;

extern VecE6 D_0893BA80[8][8];
extern OutE6 pad_snapshot;
extern PadTableE6 pad_state[1];

static inline s16 zoneE6(s32 v, s32 lo) {
    if (lo < v && v < 64)
        return 0;
    return (s16)(v + (v >= 0 ? -63 : 64));
}

void pad_update_analog(s32 arg0) {
    VecE6 v;
    PadE6 *temp_4;
    f32 var_f12, var_f13;
    s16 temp_3, var_6, var_7_4, var_10_2, var_9_2;
    s32 tooSmall;
    s32 var_10, var_11, var_7;
    s8 temp_6, var_7_2, var_8;
    u8 temp_10, temp_11, temp_2;
    VecE6 *temp_7;

    var_f13 = 0.0f;
    var_f12 = 0.0f;
    var_7 = arg0 * 140;
    temp_4 = (PadE6 *)((u8 *)&pad_state[0].pad + var_7);
    var_8 = 0;
    if (arg0 <= 0) {
        s32 lo;
        temp_2 = temp_4->x;
        temp_11 = temp_4->y;
        var_7 = temp_2 - 0x80;
        var_10 = temp_11 - 0x80;
        lo = -64;
        if (var_7 < 0) {
            var_7 = -var_7 - 1;
            var_8 = 1;
        }
        if (var_10 < 0) {
            var_10 = -var_10 - 1;
            var_8 |= 2;
        }
        if (var_7 < 0x41 && var_10 < 0x41) {
            temp_3 = temp_4->oldX;
            tooSmall = temp_3 < 64;
            var_10_2 = temp_2 & 0xFF;
            var_9_2 = temp_11 & 0xFF;
            var_7_2 = (s8)temp_2 + 0x80;
            if (!tooSmall && temp_3 <= 192) {
                if ((temp_2 < 128 && 5 < temp_3 - temp_2) || (128 < temp_2 && 5 < temp_2 - temp_3))
                    var_f13 = 1.0f;
                if ((temp_11 < 128 && 5 < temp_4->oldY - temp_11) || (128 < temp_11 && 5 < temp_11 - temp_4->oldY))
                    var_f12 = 1.0f;
            }
        } else {
            var_7 /= 16;
            var_10 /= 16;
            if (var_7 >= 8) var_7 = 7;
            if (var_10 >= 8) var_10 = 7;
            temp_7 = &D_0893BA80[var_7][var_10];
            v = *temp_7;
            temp_10 = temp_4->x;
            var_f13 = v.x;
            var_f12 = v.y;
            var_10_2 = temp_10 & 0xFF;
            var_9_2 = temp_4->y & 0xFF;
            var_7_2 = (s8)temp_10 + 0x80;
        }
        var_11 = var_8 & 1;
        if (var_11 != 0) var_f13 = -var_f13;
        if (var_8 & 2) var_f12 = -var_f12;
        temp_4->oldX = var_10_2;
        temp_4->oldY = var_9_2;
        temp_4->dx = var_f13 / 5.0f;
        temp_4->dy = var_f12 / 5.0f;
        var_7_4 = zoneE6(var_7_2, lo);
        temp_4->outX = var_7_4;
        pad_snapshot.x = temp_4->outX;
        temp_6 = (s8)temp_4->y + 0x80;
        var_6 = zoneE6(temp_6, lo);
        temp_4->outY = var_6;
        pad_snapshot.y = temp_4->outY;
    }
}