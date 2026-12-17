extern void aixp_enter_noop(void);
extern void aixp_lock(void);
extern void aixp_unlock(void);
extern void aixp_leave_noop(void);
extern void aixp_report_error(const char *);
extern void adxt_SetOutVol(void *, s32);
extern char D_0894ED28[];
extern char D_0894ED50[];

typedef struct {
    s32 pad[4];
    void *tracks[32];
    u8 pad2[0x160];
    s32 base;
    s32 offset[32];
} Tracks;

void aixp_set_track_volume(Tracks *p, s32 trno, s32 vol) {
    aixp_enter_noop();
    aixp_lock();
    if (!p) {
        aixp_report_error(D_0894ED28);
    } else if (trno >= 32) {
        aixp_report_error(D_0894ED50);
    } else {
        s32 x = p->base + vol;
        s32 *off = p->offset;
        off[trno] = vol;
        adxt_SetOutVol(p->tracks[trno], x);
    }
    aixp_unlock();
    aixp_leave_noop();
}
