extern u16 cri_utf_get_u16(void *, u32, s32) __attribute__((pure));

s16 cri_utf_get_s16(void *table, u32 row, s32 index) {
    return (s16)cri_utf_get_u16(table, row, index);
}
