typedef struct {s32 a,b,c; u32 *first; s32 d,e,f; u32 *last; u32 *map; u32 size;} Q;
typedef struct {s32 pad[9]; u32 size;} QB;
typedef struct{void*a;u32*(*alloc)(u32,s32);void*b;void(*free)(u32*);} A;
typedef struct { s8 x; } Tag;
extern A game_heap_api; extern Tag range_copy_zero_tag(Tag, Tag); extern void libc_move_overlapping_bytes(u32*,u32*,s32);
static inline const u32 *maxp(const u32 *a, const u32 *b) { return *a < *b ? b : a; }
static inline void copy_tag(void) {
    Tag a1, t1, pad, out, t2, a2;
    t1.x = 0; a1 = t1;
    t2.x = 0; a2 = t2;
    out = range_copy_zero_tag(t2, t1);
    (void)out; (void)pad;
}
static inline u32 *copyF(u32 *first, u32 *last, u32 *result) {
    copy_tag();
    if (last == first) return result;
    libc_move_overlapping_bytes(result, first, (u8*)last - (u8*)first);
    return result + (last - first);
}
static inline void copyB(u32 *first, u32 *last, u32 *result) {
    s32 len;
    copy_tag();
    len = (u8*)last - (u8*)first;
    if (len > 0) libc_move_overlapping_bytes((u32*)((u8*)result - len), first, len);
}
static inline void dealloc(u32 *m) {
    if (m) game_heap_api.free(m);
}
static inline u32 *alloc_map(u32 sz) {
    u32 *m = 0;
    if (sz) m = game_heap_api.alloc(sz * 4, 1);
    return m;
}
void deque_reallocate_map(Q *p, u32 n, u8 front) {
    s32 count = p->last - p->first + 1;
    u32 need = n + count;
    u32 *start, *end;
    u32 x;
    if (need * 2 < p->size) {
        start = p->map + (p->size - need) / 2 + (front ? n : 0);
        if (start < p->first) {
            copyF(p->first, p->last + 1, start);
        } else {
            copyB(p->first, p->last + 1, start + count);
        }
    } else {
        u32 cap = ((QB *)p)->size;
        u32 newsize = p->size + *maxp(&cap, &n) + 2;
        u32 *map = alloc_map(newsize);
        start = map + (newsize - need) / 2 + (front ? n : 0);
        copyF(p->first, p->last + 1, start);
        dealloc(p->map);
        p->map = map;
        p->size = newsize;
    }
    end = start + count - 1;
    x = *start;
    p->first = start;
    p->b = x;
    p->c = x + 128;
    x = *end;
    p->last = end;
    p->e = x;
    p->f = x + 128;
}