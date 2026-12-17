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

M2C_UNK libc_copy_bytes(s32, s32, s32);               /* extern */
s32 libc_cstring_length(s32);                             /* extern */
M2C_UNK lsc_set_stream_handle(s32, M2C_UNK);                /* extern */
M2C_UNK lsc_reset_queue_if_stopped(s32);                         /* extern */
M2C_UNK lsc_stop(s32);                         /* extern */
M2C_UNK lsc_set_seamless_loop(s32, M2C_UNK);                /* extern */
M2C_UNK movie_start_reader(void *);                      /* extern */
M2C_UNK movie_reader_open_file(s32, s32);                    /* extern */

void movie_start_file(void *arg0, s32 arg1) {
    s32 temp_17;

    temp_17 = arg0 + 0x1B4;
    libc_copy_bytes(temp_17, arg1, libc_cstring_length(arg1) + 1);
    movie_reader_open_file(M2C_FIELD(arg0, s32 *, 0x1B0), temp_17);
    lsc_stop(M2C_FIELD(arg0, s32 *, 0x31C));
    lsc_set_stream_handle(M2C_FIELD(arg0, s32 *, 0x31C), 0);
    lsc_reset_queue_if_stopped(M2C_FIELD(arg0, s32 *, 0x31C));
    lsc_set_seamless_loop(M2C_FIELD(arg0, s32 *, 0x31C), 0);
    movie_start_reader(arg0);
}
