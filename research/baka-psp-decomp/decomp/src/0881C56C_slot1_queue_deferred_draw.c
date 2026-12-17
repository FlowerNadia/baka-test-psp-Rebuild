typedef struct {
    u8 pad[0x3A0];
    s16 x;
    s16 y;
    s32 data;
    u8 mode;
    s8 layer;
    u16 active;
    u8 pad2[7];
    u8 ready;
} EventState;
extern EventState D_0896AC30;

void slot1_queue_deferred_draw(u8 a, u8 b, s32 c, s8 d, s16 e, s16 f) {
    if (a == 1) {
        if (D_0896AC30.ready == 1) {
            D_0896AC30.x = e;
            D_0896AC30.y = f;
            D_0896AC30.data = c;
            D_0896AC30.mode = b;
            D_0896AC30.layer = d;
            D_0896AC30.active = 1;
        }
    }
}
