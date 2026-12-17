/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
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

s32 texture_vram_address(M2C_UNK);                         /* extern */
M2C_UNK sceDmacMemcpy(s32, s32, M2C_UNK *);         /* extern */
M2C_UNK sceKernelDcacheInvalidateRange(s32, M2C_UNK *); /* extern */
M2C_UNK sceKernelDcacheWritebackRange(s32, M2C_UNK *); /* extern */
extern M2C_UNK movie_playback_state;
extern M2C_UNK D_88000;

void movie_upload_frame_dma(s32 arg0) {
    M2C_FIELD(&movie_playback_state, s32 *, 0x9C) = texture_vram_address(0xC000);
    sceKernelDcacheWritebackRange(arg0, &D_88000);
    sceDmacMemcpy(M2C_FIELD(&movie_playback_state, s32 *, 0x9C), arg0, &D_88000);
    sceKernelDcacheInvalidateRange(M2C_FIELD(&movie_playback_state, s32 *, 0x9C), &D_88000);
}
