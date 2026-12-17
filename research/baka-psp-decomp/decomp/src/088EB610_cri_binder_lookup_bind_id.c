/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

void *cri_binder_find_id_entry(s32);                           /* extern */
M2C_UNK cri_cs_enter(s32);                         /* extern */
M2C_UNK cri_cs_leave(s32);                         /* extern */
extern s32 cri_binder_critical_section;

s32 cri_binder_lookup_bind_id(s32 arg0) {
    s32 var_18;
    void *temp_2;

    cri_cs_enter(cri_binder_critical_section);
    temp_2 = cri_binder_find_id_entry(arg0);
    var_18 = 0;
    if (temp_2 != NULL) {
        var_18 = M2C_FIELD(temp_2, s32 *, 4);
    }
    cri_cs_leave(cri_binder_critical_section);
    return var_18;
}
