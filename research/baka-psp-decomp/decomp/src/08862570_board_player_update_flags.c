typedef struct {
    u8 pad[0xF];
    u8 flags;
} Item625;

void board_player_update_flags(Item625 *p, u8 mask, u8 on) {
    if (on) {
        p->flags = (p->flags |= mask);
    } else {
        p->flags = (p->flags &= ~mask);
    }
}