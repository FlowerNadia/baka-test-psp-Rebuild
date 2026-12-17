typedef struct {u16 id;u8 pad[4];u8 index;u8 pad7;} MenuEntry7;
typedef struct {u8 pad_0[64];u32 buttons;u32 repeat;u8 pad_48[318];u8 selected;u8 pad_187[785];u8 anim;u8 zero;u8 up;u8 down;u8 pad_49c[1128];u8 limit;s8 pos;u8 state;u8 pad_907[4];u8 page;s8 direction;s8 previous;u8 pad_90e[1];u8 style;MenuEntry7 entries[4];u8 pad_930[2];u8 pending;s8 timer;u8 pad_934[2];u8 refresh;} Menu7;
typedef struct {u8 pad[0x15f8];u8 mode;u8 pad2[7];u8 allowed[256];} Save7;
extern Menu7 dialogue_script_state;extern Save7 system_save_live;
extern void backlog_input_noop(void),backlog_apply_selected_voice_id(void),dialogue_reset_after_scenario(void);
extern s32 backlog_selected_slot(void),dialogue_render_indexed_page(u8,u8,u8,u8);
extern s32 msg_play_voice_relative(s32);
extern void slot_set_speaker(s32),slots_set_backlog_id_3c8(u16),slots_set_backlog_id_3ca(u16),sound_play_rotating_effect(s32);
static inline s32 enough(s32 n){if(n<2)return 0;return 1;}

s32 backlog_handle_input(void) {
    Menu7 *s = &dialogue_script_state;
    u8 next, limit;
    Menu7 *entry;
    s8 dir;
    s32 raw;
    u16 id;

    raw = s->timer;
    dir = s->direction;
    raw--;
    s->timer = raw;
    if ((s8)raw < 0) s->timer = 0;
    s->refresh = 0;
    if (dir == 1) next = s->pos + 1;
    else next = s->pos - 1;
    if (s->pending && dialogue_render_indexed_page((u8)(s->page + 1), next, 0, 1)) {
        s->pending = 0;
        if (s->pos != 0) {
            if (s->limit >= 2) s->style = 3;
        } else {
            if (enough(s->limit)) s->style = 2;
        }
    }
    if (s->timer != 0 || s->pending != 0) return 0;
    limit = s->limit;
    if (limit > 0) {
        if (s->repeat & 0x40) {
            if (limit < 2) {
                raw = s->pos + 1;
                s->pos = raw;
                if ((s8)raw > limit) {
                    s->pos = limit;
                    backlog_apply_selected_voice_id();
                    return 0;
                }
                s->refresh = 1;
            } else {
                if (s->pos == 0) {
                    s->pos = 1;
                    s->style = 3;
                } else {
                    s->pos++;
                    if (s->pos > limit) {
                        s->pos = limit;
                        backlog_apply_selected_voice_id();
                        return 0;
                    }
                    if (s->pos == limit) {
                        s->style = 2;
                        raw = s->page - 1;
                        s->page = raw;
                        if ((raw & 255) >= 4) s->page = 3;
                    } else {
                        s->pending = 1;
                    }
                }
                s->previous = s->direction;
                s->direction = 1;
                s->timer = 0;
                s->refresh = 2;
            }
            backlog_apply_selected_voice_id();
            sound_play_rotating_effect(2);
            s->anim = 1;
            s->up = 0;
            s->down = 1;
            s->zero = 0;
            goto finish;
        }
        if (s->repeat & 0x10) {
            if (limit < 2) {
                if (--s->pos < 0) {
                    s->pos = 0;
                    backlog_apply_selected_voice_id();
                    return 0;
                }
                s->refresh = 1;
            } else {
                if (--s->pos < 0) {
                    s->pos = 0;
                    backlog_apply_selected_voice_id();
                    return 0;
                }
                s->previous = s->direction;
                s->direction = -1;
                s->pending = 1;
                s->timer = 0;
                s->refresh = 2;
            }
            backlog_apply_selected_voice_id();
            sound_play_rotating_effect(2);
            s->anim = 1;
            s->up = 1;
            s->down = 0;
            s->zero = 0;
            goto finish;
        }
    }
    if (s->buttons & 0x2000) {
        entry = (Menu7 *)((u32)(backlog_selected_slot() << 3) + (u32)s);
        id = entry->entries[0].id;
        if (id != 0xFFFF && (system_save_live.mode == 0 || (system_save_live.mode == 2 && system_save_live.allowed[entry->entries[0].index] != 0))) {
            s->selected = entry->entries[0].index;
            msg_play_voice_relative(id);
            slot_set_speaker(255);
            slots_set_backlog_id_3c8(entry->entries[0].id);
            slots_set_backlog_id_3ca(entry->entries[0].id);
        } else {
            sound_play_rotating_effect(3);
        }
    } else if (s->buttons & 0x4000) {
        s->refresh = 0;
        dialogue_reset_after_scenario();
        sound_play_rotating_effect(1);
        s->state = 4;
    }
finish:
    backlog_input_noop();
    return 0;
}