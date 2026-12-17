extern u16 D_08930A08[];
typedef struct { u8 pad[0x248]; u8 state[8]; u16 value[8]; u8 count; } StateC;
extern StateC dialogue_script_state;
extern void dialogue_slot_set_id(u8, u16), dialogue_arm_slot1_window_fade(u8, u16), script_update_slot_priority_order(u8, u16), slot_set_transition_override(u8, u8), slot_reset_decode_state(void);
extern s32 dialogue_resolve_slot_record_id(u8, u16);
extern s32 script_resolve_character_slot_selector(u8 *, u16 *), slot_prepare_image(u8, u16);

u8 script_op_slot_prepare(u8 a, s32 b, s32 c) {
    u16 val;
    u8 id;
    s32 r;
    s32 saved = b & 0xffff;
    c &= 0xff;
    if (a == 0) {
        return 1;
    } else {
        if (c != 0) {
            r = 1;
            goto apply;
        }
        {
            val = saved;
            id = a;
            r = script_resolve_character_slot_selector(&id, &val);
            if (r != 0) {
                if (D_08930A08[id] != 0) {
                    val = dialogue_resolve_slot_record_id(id, val);
                    if (dialogue_script_state.state[id] != 1) {
                        slot_set_transition_override(id, 1);
                        r = slot_prepare_image(id, val);
                        goto apply;
                    }
                }
            }
            return 1;
        }
    apply:
        if (r == 1) {
            slot_reset_decode_state();
            if (dialogue_script_state.state[id] == 1) {
                dialogue_script_state.value[id] = val;
            } else {
                dialogue_script_state.state[id] = 1;
                dialogue_script_state.value[id] = val;
                dialogue_script_state.count++;
            }
            dialogue_arm_slot1_window_fade(id, val);
            dialogue_slot_set_id(id, val);
            script_update_slot_priority_order(id, val);
            return 1;
        }
        return 0;
    }
}
