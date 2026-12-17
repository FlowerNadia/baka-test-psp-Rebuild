extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_service_one(void*);
extern s8 D_08B16200[];
void lsc_service_all(void) {
    s8 *p, *end;
    s32 one = 1;
    lsc_entry_hook_noop();
    p = D_08B16200;
    end = p + 0x25b8;
    if (p[0] == one) {
        lsc_service_one(p);
        p += 0x238;
    } else {
        p += 0x238;
    }
    while ((s32)p < (s32)end) {
        if (p[0] == one) lsc_service_one(p);
        if (p[0x238] == one) lsc_service_one(p + 0x238);
        if (p[0x470] == one) lsc_service_one(p + 0x470);
        if (p[0x6a8] == one) lsc_service_one(p + 0x6a8);
        p += 0x8e0;
    }
    lsc_exit_hook_noop();
}