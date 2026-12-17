typedef struct {
    u8 f0;
    u8 count;
    s8 delay;
    u8 phase;
    u8 direction;
    u8 f5;
    u8 state;
    u8 done;
    s16 y;
    u16 alpha;
} FadeEntry;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    f32 (*wave)(u8);
} MathTable;

extern MathTable D_0893C00C;
extern f32 choice_wave_amplitude;
extern void wave_items_set_phase_step(s32);

u8 choice_wave_step_staggered(FadeEntry *o, u16 *hold) {
    s32 count = o->count;
    s32 i;
    u8 finished = 0;

    if (count == 0 || o->done == 1) {
        wave_items_set_phase_step(6);
        return 1;
    }

    if (o->direction == 0) {
        for (i = 0; i < count; i++) {
            if (--o[i].delay < 0) {
                o[i].delay = 0;
                if (o[i].state == 0) {
                    if ((o[i].phase += 8) <= 0x40) {
                        o[i].phase = 0xC0;
                        finished++;
                    }
                    if ((o[i].alpha += 0x10) >= 0xFF) {
                        o[i].alpha = 0xFF;
                        finished++;
                    }
                }
            }
            if (o[i].phase == 0xC0) {
                if (i == count - 1 || o[i + 1].phase == 0xC0) {
                    if (++o[i].state >= 6) {
                        o[i].state = 0;
                    }
                } else {
                    o[i].state = 1;
                }
            }
            o[i].y = (s16)(choice_wave_amplitude * D_0893C00C.wave(o[i].phase));
        }
    } else {
        for (i = 0; i < count; i++) {
            if (--o[i].delay < 0) {
                o[i].delay = 0;
                if (o[i].state == 0) {
                    if ((o[i].phase -= 8) <= 0x40) {
                        o[i].phase = 0x40;
                        finished++;
                    }
                    if ((o[i].alpha -= 0x10) >= 0xFF) {
                        o[i].alpha = 0xFF;
                        finished++;
                    }
                }
            }
            if (o[i].phase == 0xC0) {
                o[i].state = 1;
                if (i != 0) {
                    o[i - 1].state = 0;
                }
            }
            o[i].y = (s16)(choice_wave_amplitude * D_0893C00C.wave(o[i].phase));
        }
    }

    if ((finished >> 1) >= count) {
        if (hold != NULL) {
            if ((*hold += 0x20) >= 0xFF) {
                wave_items_set_phase_step(6);
                o->done = 1;
                *hold = 0xFF;
                return 1;
            }
        } else {
            wave_items_set_phase_step(6);
            o->done = 1;
            return 1;
        }
    } else if (hold != NULL) {
        *hold = 0;
    }

    return 0;
}
