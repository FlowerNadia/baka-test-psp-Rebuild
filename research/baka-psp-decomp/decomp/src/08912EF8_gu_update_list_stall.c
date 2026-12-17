typedef struct {
    u8 pad[8];
    void *stall;
    s32 busy;
    s32 status;
} ListState;

typedef struct {
    u8 pad[12];
    s32 mode;
    u8 pad10[8];
    s32 id;
    u8 pad1c[44];
    ListState *list;
} GeState;

extern GeState D_08AE9C40;
extern s32 sceGeListUpdateStallAddr(s32, void *);

s32 gu_update_list_stall(void) {
    if (D_08AE9C40.mode == 0) {
        if (D_08AE9C40.list->status == 0) {
            s32 ret = sceGeListUpdateStallAddr(D_08AE9C40.id, D_08AE9C40.list->stall);
            if (ret < 0) {
                return ret;
            }
        }
    }
    return 0;
}
