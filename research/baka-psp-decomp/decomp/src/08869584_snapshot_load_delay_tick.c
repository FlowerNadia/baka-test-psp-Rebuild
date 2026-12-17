typedef struct {
    u8 pad[0x22];
    u16 counter;
} State_08ACF9F0;

extern State_08ACF9F0 snapshot_menu_state;

s32 snapshot_load_delay_tick(void) {
    if (++snapshot_menu_state.counter >= 31) {
        return 1;
    }
    return 0;
}
