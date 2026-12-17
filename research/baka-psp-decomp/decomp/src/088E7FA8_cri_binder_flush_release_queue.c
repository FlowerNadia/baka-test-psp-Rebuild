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

M2C_UNK cri_binder_release_queued_by_tag(M2C_UNK);                     /* extern */
M2C_UNK cri_binder_set_queued_tags(M2C_UNK);                     /* extern */
M2C_UNK cri_cs_enter(s32);                         /* extern */
M2C_UNK cri_cs_leave(s32);                         /* extern */
extern s32 cri_binder_critical_section;
extern s32 cri_binder_release_queue_lock;

s32 cri_binder_flush_release_queue(void) {
    cri_cs_enter(cri_binder_release_queue_lock);
    cri_binder_set_queued_tags(0);
    cri_cs_enter(cri_binder_critical_section);
    cri_binder_release_queued_by_tag(0);
    cri_cs_leave(cri_binder_critical_section);
    cri_cs_leave(cri_binder_release_queue_lock);
    return 0;
}
