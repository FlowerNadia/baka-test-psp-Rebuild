typedef struct {
    s32 code;
    char *msg;
} ErrEntry;
extern char D_089544F0[];
extern ErrEntry D_089545E0[];

char *cri_error_code_string(s32 err) {
    s32 i = 0;
    if (D_089545E0[0].msg != NULL) {
        for (;;) {
            if (D_089545E0[i].code == err) {
                return *(char **)((char *)(&D_089545E0[0].msg) + i * 8);
            }
            i++;
            if (*(char **)((char *)(&D_089545E0[0].msg) + i * 8) == NULL) {
                break;
            }
        }
    }
    return D_089544F0;
}