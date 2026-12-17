extern u16 slot_get_current_image_id(u8);
extern u16 slot_get_target_image_id(u8);
extern struct {
    u8 pad[0x214];
    u8 status[1];
} dialogue_script_state;

void dialogue_update_slot0_image_status(u8 a) {
    u8 ch = 0;
    if (slot_get_current_image_id(ch) != 0xFFFF && slot_get_target_image_id(ch) != 0xFFFF) {
        dialogue_script_state.status[a] = 1;
    } else if (slot_get_current_image_id(ch) != 0xFFFF || slot_get_target_image_id(ch) != 0xFFFF) {
        dialogue_script_state.status[a] = 2;
    } else {
        dialogue_script_state.status[a] = 0;
    }
}