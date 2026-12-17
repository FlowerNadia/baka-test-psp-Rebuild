typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        u64 ll;
        u32 l[2];
    } fraction;
} fp_number_type;

typedef union {
    f64 value;
    u64 value_raw;
} FLO_union_type;

extern void __unpack_d(FLO_union_type *, fp_number_type *);

static inline int isnan_fp(const fp_number_type *x) {
    return __builtin_expect(x->class == CLASS_SNAN || x->class == CLASS_QNAN, 0);
}

static inline int isinf_fp(const fp_number_type *x) {
    return __builtin_expect(x->class == CLASS_INFINITY, 0);
}

static inline int iszero_fp(const fp_number_type *x) {
    return __builtin_expect(x->class == CLASS_ZERO, 0);
}

s32 __fixdfsi(f64 arg_a) {
    fp_number_type a;
    s32 tmp;
    FLO_union_type au;

    au.value = arg_a;
    __unpack_d(&au, &a);

    if (iszero_fp(&a))
        return 0;
    if (isnan_fp(&a))
        return 0;
    if (isinf_fp(&a))
        return a.sign ? (-2147483647 - 1) : 2147483647;
    if (a.normal_exp < 0)
        return 0;
    if (a.normal_exp >= 31)
        return a.sign ? (-2147483647 - 1) : 2147483647;
    tmp = a.fraction.ll >> (60 - a.normal_exp);
    return a.sign ? -tmp : tmp;
}
