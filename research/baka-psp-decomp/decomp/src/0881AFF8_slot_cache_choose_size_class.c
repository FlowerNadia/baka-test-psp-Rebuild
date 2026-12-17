typedef struct {s16 count;u16 size;s32 base;s16 (*entries)[2];s32 active;} Bank;
typedef struct {s32 a,offset,b;u16 (*items)[2];s32 pad[4];} Group;
extern Bank D_089587E0[4];extern u8 D_0896AC30[];extern Group D_089722A0[];

s32 slot_cache_choose_size_class(u8 a, s16 b) {
    s32 i;
    s32 ret;
    if (!D_0896AC30[0x3B1]) return 0;
    for (i = 0; i < 4; i++) {
        if (D_089587E0[i].size >= D_089722A0[a].items[b + D_089722A0[a].offset][1]) {
            ret = (u8)i;
            goto done;
        }
    }
    ret = 255;
done:
    return ret;
}
