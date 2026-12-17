typedef struct {
    u8 pad[0x2C];
    u16 slots[5];
} Foo;

extern Foo *battle_get_fighter(u8);

void battle_append_damage(u8 a, u16 b) {
    u16 *slots = battle_get_fighter(a)->slots;
    s32 i;
    for (i = 0; i < 5; i++) {
        if (slots[i] == 0xFFFF) {
            slots[i] = b;
            break;
        }
    }
}