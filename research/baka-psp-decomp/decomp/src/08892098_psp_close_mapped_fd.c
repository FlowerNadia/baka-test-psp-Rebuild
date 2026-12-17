extern s32 sceIoClose(s32);
extern s32 sceKernelStdin(void), sceKernelStdout(void), sceKernelStderr(void);

typedef union {
    u64 d;
    struct {
        s32 lo;
        s32 hi;
    } s;
} Pair;

s32 psp_close_mapped_fd(s32 a) {
    s32 v, r;
    Pair u1,u2,u3;
    u1.s.lo = a;
    u1.s.hi = 1;
    if (a == u1.s.hi)
        goto case1;
    u3.s.lo=a;
    u2=u1;
    u2.s.hi = (a < 2);
    if (u2.s.hi)
        goto lt2;
    u3.s.hi=2;
    if (u3.s.lo == u3.s.hi)
        goto case2;
def:
    v = u3.s.lo;
join:
    r = -9;
    if (v >= 0)
        r = sceIoClose(v);
    return r;
case2:
    v = sceKernelStderr();
    goto join;
lt2:
    if (u3.s.lo != 0)
        goto def;
    v = sceKernelStdin();
    goto join;
case1:
    v = sceKernelStdout();
    goto join;
}