typedef struct {u8 pad0[0x2c];s32 result;u8 pad30[0x5dc-0x30];s32 choice;u8 pad5e0[0x834-0x5e0];s32 busy;u8 pad838;u8 state;} SavePoll;
extern SavePoll savedata_work;
extern void savedata_fill_sfo_text(void);
extern void savedata_start(void);
extern void savedata_prepare_secure_write(s32, s32, s32, void *, s32, s32, void *);
extern s32 sceUtilitySavedataGetStatus(void);
static inline s32 detail_result(void) {
    s32 ret;
    if (savedata_work.choice == 1) {
        ret = -1;
    } else if (savedata_work.choice == 0) {
        ret = 1;
    } else {
        ret = -99;
    }
    return ret;
}
s32 savedata_write_file_tick(s32 a0, s32 a1, s32 a2, void *a3, s32 a4, s32 a5, void *a6) {
    s32 r;
    switch (savedata_work.state) {
    case 0:
        savedata_prepare_secure_write(a0, a1, a2, a3, a4, a5, a6);
        savedata_fill_sfo_text();
        savedata_start();
        savedata_work.state++;
        break;
    case 1:
        if ((sceUtilitySavedataGetStatus() | savedata_work.busy) == 0) {
            switch (savedata_work.result) {
            case (s32)0x80110323:
                r = -5;
                break;
            case 0:
                r = 1;
                break;
            case 2:
                r = detail_result();
                break;
            default:
                r = savedata_work.result < 0 ? -99 : -1;
                break;
            }
            savedata_work.state = 0;
            return r;
        }
        break;
    default:
        savedata_work.state = 0;
        break;
    }
    return 0;
}
