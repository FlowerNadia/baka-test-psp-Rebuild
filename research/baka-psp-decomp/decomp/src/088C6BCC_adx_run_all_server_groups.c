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

M2C_UNK svm_exec_server_group_0();                            /* extern */
M2C_UNK svm_exec_server_group_1();                            /* extern */
M2C_UNK svm_exec_server_group_2();                            /* extern */
M2C_UNK svm_exec_server_group_3();                            /* extern */
M2C_UNK svm_exec_server_group_4();                            /* extern */
M2C_UNK svm_exec_server_group_5();                            /* extern */
M2C_UNK svm_exec_server_group_6();                            /* extern */
M2C_UNK svm_exec_server_group_7();                            /* extern */

s32 adx_run_all_server_groups(void) {
    svm_exec_server_group_0();
    svm_exec_server_group_1();
    svm_exec_server_group_2();
    svm_exec_server_group_3();
    svm_exec_server_group_5();
    svm_exec_server_group_6();
    svm_exec_server_group_7();
    svm_exec_server_group_4();
    return 0;
}
