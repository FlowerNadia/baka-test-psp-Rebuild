typedef struct {
    char pad[828];
} Rec;

extern void (*aix_demux_before_service_callback)(s32);
extern s32 aix_demux_before_service_arg;
extern void (*aix_demux_after_service_callback)(s32);
extern s32 aix_demux_after_service_arg;
extern Rec aix_demux_pool[4];

extern void aixp_lock(void);
extern void aixp_unlock(void);
extern void aix_demux_service_step(void *);

void aix_demux_service_all(void) {
    s32 i, j;

    if (aix_demux_before_service_callback != NULL) {
        aix_demux_before_service_callback(aix_demux_before_service_arg);
    }

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            aixp_lock();
            aix_demux_service_step(&aix_demux_pool[j]);
            aixp_unlock();
        }
    }

    if (aix_demux_after_service_callback != NULL) {
        aix_demux_after_service_callback(aix_demux_after_service_arg);
    }
}
