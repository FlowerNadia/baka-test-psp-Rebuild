typedef struct FadeItem {
    u8 x, count;
    s8 delay;
    u8 level, mode, sound, z, done;
    u32 unk8;
    f32 ratio;
    u16 unk10, alpha;
} FadeItem;

typedef struct FadeMath {
    void *a, *b, *c;
    f32 (*curve)(u32);
} FadeMath;

extern FadeMath D_0893C00C;
extern s32 ui_fade_item_level_step;
extern void sound_play_rotating_effect(s32);

u8 ui_fade_items_step(FadeItem *p, u16 *out) {
    u8 count = p->count;
    u8 done = 0;
    s32 i;
    f32 f;

    if (!count) {
        return 1;
    } else if (p->done == 1) {
        return 1;
    } else {
        if (p->mode == 0) {
            for (i = 0; i < count; i++) {
                if (--p[i].delay < 0) {
                    u8 sound = p->sound;
                    p[i].delay = 0;
                    if (sound == 1 && p->delay == 0 && p->alpha == 0) {
                        sound_play_rotating_effect(5);
                        p->sound = 0;
                    }
                    if ((p[i].level += ui_fade_item_level_step) >= 80) {
                        p[i].level = 80;
                        done++;
                    }
                    if ((p[i].alpha += 16) >= 255) {
                        p[i].alpha = 255;
                        done++;
                    }
                }
                if (p[i].level == 80) {
                    f = 1.0f;
                } else {
                    f = D_0893C00C.curve(p[i].level) / D_0893C00C.curve(80);
                }
                p[i].ratio = f;
            }
        } else {
            for (i = 0; i < count; i++) {
                if (--p[i].delay < 0) {
                    p[i].delay = 0;
                    p[i].level -= ui_fade_item_level_step;
                    if (p[i].level <= 0 || p[i].level >= 80) {
                        p[i].level = 0;
                        done++;
                    }
                    if ((p[i].alpha -= 16) >= 255) {
                        p[i].alpha = 0;
                        done++;
                    }
                }
                if (p[i].level == 0) {
                    f = 0.0f;
                } else {
                    f = D_0893C00C.curve(p[i].level) / D_0893C00C.curve(80);
                }
                p[i].ratio = f;
            }
        }
        if ((done >> 1) >= count) {
            if (out) {
                if ((*out += 32) >= 255) {
                    p->done = 1;
                    *out = 255;
                    return 1;
                }
            } else {
                p->done = 1;
                return 1;
            }
        } else if (out) {
            *out = 0;
        }
        return 0;
    }
}
