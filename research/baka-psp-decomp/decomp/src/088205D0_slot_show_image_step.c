typedef struct { f32 value; u8 a, b, p[2]; } Slot;
typedef struct {
    u8 p[8];
    u8 f8, index, fA, pB;
    u16 id;
    u8 q[22];
    u16 value, prev, values[2];
    u8 r[2];
    u8 f2e, state, ids[2], s[2];
    s32 flags;
    Slot slots[2];
    u8 t[4];
    u8 f4c, f4d, u[6], cur, target, v[42];
} Track;
typedef struct {
    Track rec[7];
    u8 p[0x1b];
    u8 f39b;
    u8 q[14];
    u16 status;
    u8 r[6];
    u8 a, b;
    u8 s[4];
    u8 reset;
} Audio;
typedef struct { u8 p[0xfc]; u8 val; } Other;

extern Audio D_0896AC30;
extern Other scenario_session;
extern s32 slot_resolve_target_record(s32, s32), slot_can_reuse_image(s32, s32, s32), slot_try_change_anim_mode(s32, s32), slot_record_character_id(s32), slot1_lookup_palette_param(s32), slot_step_image_transition(s32, s32, u32);
extern void slot_set_anim_mode(s32, s32), slot_anim_copy_to_other_bank(s32, s32), slot_anim_reset_counters(s32, s32), slot_set_speaker(s32), slot_set_action(s32, s32);

static inline void copy_slot(u8 n, u8 j) {
    if (n < 7 && j < 2) {
        s32 src = j ^ 1;
        D_0896AC30.rec[n].slots[j].value = D_0896AC30.rec[n].slots[src].value;
        D_0896AC30.rec[n].slots[j].a = D_0896AC30.rec[n].slots[src].a;
        D_0896AC30.rec[n].slots[j].b = D_0896AC30.rec[n].slots[src].b;
    }
}

s32 slot_show_image_step(u8 n, u16 arg1, u32 arg2) {
    u16 id = slot_resolve_target_record(n, arg1);
    if (slot_can_reuse_image(n, id, 0)) {
        if (n == 1) {
            D_0896AC30.reset = 0;
        }
        if (D_0896AC30.rec[n].cur != D_0896AC30.rec[n].target) {
            if (arg2 >= 255) {
                slot_set_anim_mode(n, D_0896AC30.rec[n].target);
            } else if (!slot_try_change_anim_mode(n, D_0896AC30.rec[n].target)) {
                return 0;
            }
            D_0896AC30.rec[n].cur = D_0896AC30.rec[n].target;
        }
        slot_anim_copy_to_other_bank(n, D_0896AC30.rec[n].index);
        if (n == 0) {
            D_0896AC30.f39b = (id != 0xFFFF);
        }
        if (D_0896AC30.rec[n].prev != D_0896AC30.rec[n].value) {
            slot_anim_reset_counters(n, 1);
        }
        {
            u8 index = D_0896AC30.rec[n].index;
            D_0896AC30.rec[n].prev = D_0896AC30.rec[n].value;
            D_0896AC30.rec[n].values[index] = D_0896AC30.rec[n].prev;
        }
        D_0896AC30.rec[n].f8 = 0;
        D_0896AC30.rec[n].f2e = 0;
        D_0896AC30.rec[n].state = slot_record_character_id(n);
        D_0896AC30.rec[n].f4c = 0;
        if (id != 0xFFFF) {
            copy_slot(n, D_0896AC30.rec[n].index ^ 1);
        }
        if (n != 1) {
            slot_set_speaker(n);
        } else if (slot1_lookup_palette_param(id) != 255) {
            scenario_session.val = slot1_lookup_palette_param(id);
        }
        D_0896AC30.rec[n].f4d = 0;
        D_0896AC30.b = D_0896AC30.a;
        return 1;
    }
    if (slot_step_image_transition(n, id, arg2)) {
        if (n == 1) {
            D_0896AC30.reset = 0;
        }
        D_0896AC30.rec[n].flags = 256;
        D_0896AC30.rec[n].id = id;
        D_0896AC30.rec[n].prev = D_0896AC30.rec[n].value;
        D_0896AC30.rec[n].fA = 0;
        D_0896AC30.rec[n].f4c = 0;
        if (n == 1 && D_0896AC30.a) {
            D_0896AC30.status = 1;
        }
        slot_set_action(n, 255);
        if (id == 0xFFFF) {
            D_0896AC30.rec[n].state = 255;
            slot_anim_reset_counters(n, 0);
        } else {
            D_0896AC30.rec[n].state = D_0896AC30.rec[n].ids[D_0896AC30.rec[n].index];
        }
    }
    return 0;
}
