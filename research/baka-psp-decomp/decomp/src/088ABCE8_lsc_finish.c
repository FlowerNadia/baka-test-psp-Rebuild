typedef struct R {
    s8 active;
    u8 pad[0x237];
} R;

extern s32 D_08ADB1C8;
extern R D_08B16200[17];
extern void lsc_destroy(R *);
extern void memset(void *, s32, s32);
extern void lsc_set_error_callback(s32, s32);

void lsc_finish(void) {
    s32 i;
    if (--D_08ADB1C8 != 0) {
        return;
    }
    for (i = 0; i < 17; i++) {
        if (D_08B16200[i].active == 1) {
            lsc_destroy(&D_08B16200[i]);
        }
    }
    memset(D_08B16200, 0, sizeof(D_08B16200));
    lsc_set_error_callback(0, 0);
}