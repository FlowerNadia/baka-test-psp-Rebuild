extern s32 pspci_preopen_table[];
extern s32 libc_cstring_length(u32);
extern s32 pspci_compare_path_byte(s32, s32);

typedef struct {
    long a, b;
} Pair;

typedef struct {
    s32 a;
    volatile s32 b;
} OutPair;

static inline __attribute__((always_inline)) int cmp5(u32 a, u32 b, s32 n) {
    s32 j = 0, r;
    s8 *pa, *pb;
    if (n <= 0) return 0;
    r = n & 3;
    if (__builtin_expect(n >= 2, 0)) {
        if (r == 0) goto loop;
        if (r < 2) goto first;
        if (r >= 3) {
            if (pspci_compare_path_byte(*(s8 *)(a + j), *(s8 *)(b + j))) return 1;
            j++;
        }
        if (pspci_compare_path_byte(*(s8 *)(a + j), *(s8 *)(b + j))) return 1;
        j++;
    }
first:
    if (pspci_compare_path_byte(*(s8 *)(a + j), *(s8 *)(b + j))) return 1;
    j++;
    if (j >= n) return 0;
loop:
    pa = (s8 *)(j + a);
    pb = (s8 *)(j + b);
body:
    j += 4;
    if (pspci_compare_path_byte(pa[0], pb[0])) return 1;
    if (pspci_compare_path_byte(pa[1], pb[1])) return 1;
    if (pspci_compare_path_byte(pa[2], pb[2])) return 1;
    if (pspci_compare_path_byte(pa[3], pb[3])) return 1;
    pa += 4;
    pb += 4;
    if (j < n) goto body;
    return 0;
}

void pspci_find_preopen_entry(OutPair *out, u32 name, u32 base, s32 count) {
    s32 i, n;
    u32 p;
    for (i = 0; i < count; i++) {
        p = base + (pspci_preopen_table[2] * 8 + i * (pspci_preopen_table[3] + 1));
        n = libc_cstring_length(name);
        if (n == libc_cstring_length(p) && !cmp5(name, p, n)) {
            s32 a = ((Pair *)base)[i].a, b = ((Pair *)base)[i].b;
            out->b = b;
            out->a = a;
            return;
        }
    }
    ((volatile Pair *)out)->b = 0;
    ((volatile Pair *)out)->a = 0;
}
