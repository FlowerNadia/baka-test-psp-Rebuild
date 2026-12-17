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

M2C_UNK crifs_clear_binder_registry();                            /* extern */
s32 cri_cs_create_lwmutex(M2C_UNK *, M2C_UNK);              /* extern */
extern s32 crifs_binder_lock;
extern M2C_UNK D_08AE6D94;

void crifs_init_binder_registry(void) {
    crifs_binder_lock = cri_cs_create_lwmutex(&D_08AE6D94, 0x48);
    crifs_clear_binder_registry();
}
