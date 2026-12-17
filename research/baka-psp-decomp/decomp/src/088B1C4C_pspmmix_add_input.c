typedef struct {
    s32 unk;
    s32 count;
    void *slots[32];
} SlotList;

s32 pspmmix_add_input(SlotList *a, void *b) {
    s32 i;
    void **s;

    if (a == 0 || b == 0) {
        return -1;
    }
    s = a->slots;
    for (i = 0; i < 32; i++) {
        if (s[i] == 0) {
            s[i] = b;
            a->count++;
            break;
        }
    }
    return i;
}
