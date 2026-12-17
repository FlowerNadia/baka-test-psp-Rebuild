typedef struct MathException {
    s32 type;
    char *name;
    f64 arg1, arg2, retval;
    s32 err;
} MathException;
extern f64 math_sqrt_core_f64(f64);
extern s32 math_isnan_f64(f64);
extern s32 math_exception_unhandled(MathException *);
extern s32 *libc_errno_location(void);
extern s32 D_08955270;
extern char D_08955240[];
const f64 D_08955248 = 0.0;

f64 sqrt(f64 x) {
    f64 z = math_sqrt_core_f64(x);
    MathException e;
    if (D_08955270 != -1 && !math_isnan_f64(x) && x < D_08955248) {
        e.type = 1;
        e.name = D_08955240;
        e.err = 0;
        e.arg2 = x;
        e.arg1 = x;
        if (D_08955270 == 0) {
            e.retval = D_08955248;
        } else {
            e.retval = D_08955248 / D_08955248;
        }
        if (D_08955270 == 2) {
            *libc_errno_location() = 33;
        } else if (!math_exception_unhandled(&e)) {
            *libc_errno_location() = 33;
        }
        if (e.err) {
            volatile s32 err = e.err;
            s32 *p = libc_errno_location();
            *p = err;
        }
        return e.retval;
    }
    return z;
}
