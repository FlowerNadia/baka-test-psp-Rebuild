typedef struct {
    s8 state, active;
    s16 pad;
    s32 count;
    s32 slots[32];
    s32 pad88[2];
    s32 levels[32][2];
} Slots;

void pspmmix_set_input_gain(Slots *p, u32 i, u32 j, s32 v) {
    if (p != NULL) {
        if (i < 32) {
            if (j < 2) {
                if (v > 255) {
                    v = 255;
                }
                if (v < 0) {
                    v = 0;
                }
                p->levels[i][j] = v;
            }
        }
    }
}
