typedef struct {
    void (*fn)(s32, char *);
    s32 arg;
} LogCB;
extern LogCB D_08AE5A58;
extern char D_08B21DB0[];
extern s32 crw_strncpy_ignoring_capacity(char *, s32, const char *, s32);

void svm_report_error(const char *a) {
    if (a == NULL) {
        D_08AE5A58.fn(D_08AE5A58.arg, NULL);
    } else {
        crw_strncpy_ignoring_capacity(D_08B21DB0, 256, a, 255);
        if (__builtin_expect(D_08AE5A58.fn != NULL, 0)) {
            D_08AE5A58.fn(D_08AE5A58.arg, D_08B21DB0);
        }
    }
}
