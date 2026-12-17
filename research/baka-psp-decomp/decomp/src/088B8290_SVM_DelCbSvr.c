typedef struct {
    void (*fn)(s32);
    s32 arg;
} CB;

typedef struct {
    s32 cb;
    void *arg;
    char *name;
} Server;

typedef struct {
    void (*cb)(void *, char *);
    void *arg;
} ErrorCB;

extern CB D_08AE57C8;
extern volatile CB D_08AE57D0;
extern volatile s32 D_08AE57BC, D_08AE57C0;
extern char D_0894C86C[];
extern char D_0894C8B4[], D_0894C8D4[], D_08B21DB0[];
extern Server D_08AE57D8[8][6];
extern ErrorCB D_08AE5A58;

extern void svm_report_errorf(char *, ...);
extern char *crw_strncpy_ignoring_capacity(char *, s32, char *, s32);

static inline void lock(s32 type) {
    if (D_08AE57C8.fn) {
        D_08AE57C8.fn(D_08AE57C8.arg);
        if (!D_08AE57BC) {
            D_08AE57C0 = type;
        }
        D_08AE57BC++;
    }
}

static inline void unlock(void) {
    if (D_08AE57D0.fn) {
        D_08AE57BC--;
        if (!D_08AE57BC) {
            if (D_08AE57C0 != 1) {
                svm_report_errorf(D_0894C86C, D_08AE57C0, 1);
            }
            D_08AE57C0 = 0;
        }
        D_08AE57D0.fn(D_08AE57D0.arg);
    }
}

static inline void report(char *s) {
    if (!s) {
        D_08AE5A58.cb(D_08AE5A58.arg, 0);
        return;
    }
    crw_strncpy_ignoring_capacity(D_08B21DB0, 256, s, 255);
    if (!D_08AE5A58.cb) {
        return;
    }
    D_08AE5A58.cb(D_08AE5A58.arg, D_08B21DB0);
}

void SVM_DelCbSvr(u32 type, u32 id) {
    lock(1);
    if (id >= 6) {
        report(D_0894C8B4);
    } else if (type >= 8) {
        report(D_0894C8D4);
    } else {
        D_08AE57D8[type][id].cb = 0;
        *(s32 *)((char *)D_08AE57D8 + type * 72 + id * 12 + 4) = 0;
        *(s32 *)((char *)D_08AE57D8 + type * 72 + id * 12 + 8) = 0;
    }
    unlock();
}