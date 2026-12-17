typedef struct{char p[0x24];s32 size;s16 x,flag;s32 z[4];s32 p3c,status,value;}Stream74;
extern void cpk_gtoc_read_group(Stream74*,void*,s32);extern s32 cpk_gtoc_stack_depth,cpk_gtoc_group_stack[];
s32 cpk_gtoc_next_group(Stream74 *s, s32 b, s32 *out) {
    s32 t;
    cpk_gtoc_read_group(s, &s->p3c, b);
    *out = s->value;
    t = s->status;
    if (*out != 0 && *out == -s->size) return -2;
    if (s->flag == 0) return -1;
    if (t < 0 && s->size == -t) {
        if (*out >= 0) return -1;
        if (cpk_gtoc_stack_depth == 0) return -2;
    }
    if (*out < 0) {
        if (cpk_gtoc_stack_depth != 0 && cpk_gtoc_group_stack[cpk_gtoc_stack_depth - 1] == *out) {
            cpk_gtoc_stack_depth--;
            return __builtin_abs(t);
        }
        cpk_gtoc_group_stack[cpk_gtoc_stack_depth++] = *out;
        return -*out;
    }
    return __builtin_abs(t);
}
