typedef struct {
    u32 id;
    void *ptr;
} Entry;

extern u8 *cri_binder_id_table;
extern s32 cri_binder_id_count;

Entry *cri_binder_find_id_entry(u32 id) {
    s32 hi = cri_binder_id_count - 1;
    u8 *tbl = cri_binder_id_table;
    s32 lo = 0;
    if (id == 0) {
        return NULL;
    }
    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        s32 off = mid * 8;
        Entry *p = (Entry *)(tbl + off);
        if (p->id == id) {
            return p;
        }
        if (p->id < id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}
