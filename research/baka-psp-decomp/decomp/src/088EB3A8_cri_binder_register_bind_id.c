typedef struct Entry { u32 id; u32 obj; } Entry;
typedef struct { u8 pad[20]; u32 id; } Binder;
extern u32 cri_binder_next_bind_id;
extern s32 cri_binder_id_capacity, cri_binder_id_count;
extern Entry *cri_binder_id_table;
extern char cri_binder_id_overflow_error[];
extern void cri_binder_advance_bind_id(void);
extern Entry *cri_binder_make_id_slot(s32);
extern s32 cri_binder_find_id_entry(u32);
extern void cri_report_error(s32, char *);

Entry *cri_binder_register_bind_id(Binder *p) {
    Entry *e;
    s32 tries, lo, hi, mid, index;
    if (!cri_binder_id_table) return 0;
    if (cri_binder_id_count >= cri_binder_id_capacity) {
        cri_report_error(0, cri_binder_id_overflow_error);
        return 0;
    }
    tries = 0;
    while (cri_binder_find_id_entry(cri_binder_next_bind_id)) {
        cri_binder_advance_bind_id();
        if (tries++ >= 1001) return 0;
    }
    if (!cri_binder_id_count) {
        e = cri_binder_id_table;
    } else {
        Entry *endp = (Entry *)(cri_binder_id_count * 8 + (u32)cri_binder_id_table);
        if (endp[-1].id < cri_binder_next_bind_id) {
            e = endp;
        } else if (cri_binder_next_bind_id < cri_binder_id_table[0].id) {
            e = cri_binder_make_id_slot(0);
        } else {
            hi = cri_binder_id_count - 1;
            lo = 0;
            index = 0;
            while (lo <= hi) {
                s32 off;
                Entry *ep;
                mid = (lo + hi) / 2;
                off = mid * 8;
                ep = (Entry *)((u8 *)cri_binder_id_table + off);
                if (ep->id < cri_binder_next_bind_id && cri_binder_next_bind_id < ep[1].id) {
                    index = mid + 1;
                    break;
                }
                if (ep->id >= cri_binder_next_bind_id) hi = mid - 1;
                else lo = mid + 1;
            }
            e = cri_binder_make_id_slot(index);
        }
    }
    p->id = cri_binder_next_bind_id;
    e->id = cri_binder_next_bind_id;
    e->obj = (u32)p;
    cri_binder_advance_bind_id();
    cri_binder_id_count++;
    return e;
}