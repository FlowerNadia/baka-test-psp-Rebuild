typedef struct {
    s8 state;
    s8 unk;
    s8 mode;
    char pad[125];
} Entry4;

extern Entry4 pspci_file_pool[];

s32 pspci_any_read_pending(void) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (pspci_file_pool[i].state == 1 && pspci_file_pool[i].mode == 2) {
            return 1;
        }
    }
    return 0;
}
