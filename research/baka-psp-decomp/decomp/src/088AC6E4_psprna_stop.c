typedef struct RNAChild RNAChild;
typedef struct RNAVTable { void (*f[5])(RNAChild *); void (*reset)(RNAChild *); } RNAVTable;
struct RNAChild { RNAVTable *vt; };
typedef struct RNAState {
    s8 active;
    char pad1[3];
    s32 channels;
    RNAChild *children[2];
    void *handle;
    s32 value;
    s32 x18, total;
    s32 balance[2];
    s32 volume;
    s8 flag2c, count;
    char pad2e[3];
    s8 mode, flag32;
} RNAState;

extern void pspm_stop_player(void *);
extern void pspm_start_player(void *);

static inline __attribute__((always_inline)) void rna_set_mode(RNAState *p, s32 mode) {
    s32 i;
    RNAChild **q;
    p->mode = mode;
    if (mode != 1) {
        pspm_stop_player(p->handle);
        p->flag32 = 1;
        p->flag2c = 0;
    } else {
        s32 n = p->count;
        p->value = 0;
        i = 0;
        if (n > 0) {
            q = p->children;
            do {
                RNAChild *c = *q;
                ++i;
                ++q;
                c->vt->reset(c);
            } while (i < p->count);
        }
        pspm_start_player(p->handle);
    }
}

void psprna_stop(RNAState *p) {
    rna_set_mode(p, 0);
    p->mode = 0;
}