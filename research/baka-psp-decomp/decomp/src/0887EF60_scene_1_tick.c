typedef struct {
    u8 pad[0xB4];
    u8 state;
    u8 active;
    u8 pad2[4];
    u8 index;
    u8 pad3;
    u16 timer;
    u8 pad4[10];
} Sequence;

typedef struct {
    u16 id;
    u16 type;
    u16 duration;
    u16 skippable;
} Step;

extern Sequence title_scene_state;
extern const Step D_08940958[];
typedef s32 (*Callback)(s32);
extern Callback fade_api[];
extern Callback pad_api[];
extern Callback scene_api[];
extern void slot_draw_crossfade_at(s32, s32, s32, s32, s32);
extern void media_playback_init(u16, s32, s32, s32);
extern s32 slot_prepare_and_show(s32, u16, s32);
extern s32 media_playback_tick(s32);

void scene_1_tick(void) {
    switch (title_scene_state.state) {
        case 0: {
            const Step *s = &D_08940958[title_scene_state.index];
            if (s->id == 0xFFFF) {
                title_scene_state.state = 3;
            } else if (s->type != 0) {
                media_playback_init(s->id, s->skippable ? 0x6000 : 0, 1, 0);
                title_scene_state.state = 2;
                title_scene_state.active = 0;
            } else {
                if (slot_prepare_and_show(1, s->id, 0x100)) {
                    title_scene_state.state = 1;
                    title_scene_state.active = 1;
                }
            }
            break;
        }
        case 1:
            if (fade_api[8](16)) {
                title_scene_state.state = 2;
            }
            break;
        case 2:
            if (D_08940958[title_scene_state.index].type) {
                if (media_playback_tick(0)) {
                    title_scene_state.state = 3;
                }
            } else {
                s32 buttons = pad_api[4](0);
                if (D_08940958[title_scene_state.index].skippable && (buttons & 0x6000)) {
                    title_scene_state.timer = D_08940958[title_scene_state.index].duration;
                }
                if (++title_scene_state.timer > D_08940958[title_scene_state.index].duration) {
                    title_scene_state.state = 3;
                    title_scene_state.timer = 0;
                }
            }
            break;
        case 3:
            if (fade_api[9](16)) {
                title_scene_state.active = 0;
                title_scene_state.state = (++title_scene_state.index >= 6) ? 4 : 0;
            }
            break;
        case 4:
            scene_api[5](2);
            break;
    }

    if (title_scene_state.active) {
        slot_draw_crossfade_at(1, 0, 0, 0, 0);
    }
}