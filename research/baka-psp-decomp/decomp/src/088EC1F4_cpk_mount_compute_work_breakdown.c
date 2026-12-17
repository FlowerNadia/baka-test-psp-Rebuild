/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 cpk_mount_align_up_32(s32);                             /* extern */
s32 cpk_mount_header_work_size(s32);                             /* extern */
s32 cpk_mount_itoc_work_size(M2C_UNK, s32, s32);               /* extern */
s32 cpk_toc_work_block_count();                                /* extern */
s32 cpk_gtoc_work_block_count();                                /* extern */

s32 cpk_mount_compute_work_breakdown(void *arg0, void *arg1, s32 arg2) {
    s32 temp_19;
    s32 temp_2;
    s32 temp_2_2;
    s32 temp_2_3;

    temp_19 = cpk_mount_header_work_size(arg2);
    temp_2 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_2 > 0) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (cpk_mount_align_up_32(temp_2) + arg2);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + (cpk_toc_work_block_count() * 0x34) + 0x34);
    }
    temp_2_2 = M2C_FIELD(arg1, s32 *, 0);
    if (temp_2_2 > 0) {
        M2C_FIELD(arg0, s32 *, 0) = cpk_mount_itoc_work_size(0, temp_2_2, arg2);
    }
    temp_2_3 = M2C_FIELD(arg1, s32 *, 8);
    if (temp_2_3 > 0) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (cpk_mount_align_up_32(temp_2_3) + arg2);
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + (cpk_gtoc_work_block_count() * 0x34) + 0x34);
    }
    return temp_19;
}
