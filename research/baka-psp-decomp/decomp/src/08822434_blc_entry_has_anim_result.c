#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
typedef s32 M2C_UNK;
extern u8 blc_cache;
s32 blc_entry_has_anim_result(s32 arg0) {
    if (M2C_FIELD((((arg0 & 0xFFFF) * 0x10) + (u32)&blc_cache), u8 *, 0xDB) != 0) {
        return 1;
    }
    return 0;
}