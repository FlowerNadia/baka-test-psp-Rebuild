typedef struct {
    u8 pad0[0x26];
    u8 a;
    u8 b;
    u8 c;
    u8 pad1[3];
    u16 value;
    u8 pad2[2];
    u8 flag;
    u8 pad3[7];
    u8 data[64];
    u8 pad4[0x154 - 0x78];
} Row;

typedef struct {
    Row rows[4];
    u8 pad1[0x5DD - 0x550];
    u8 selected;
    u8 pad2;
    u8 ready;
    u8 pad3[0x600 - 0x5E0];
    u16 saved;
    u8 flag;
    u8 pad4[0x648 - 0x603];
} State;

typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u8 data[64];
    u8 flag;
    u8 active;
    u16 value;
    u8 pad[0x70 - 0x48];
} Record;

typedef struct {
    void *pad[7];
    void (*fn)(void);
} Callbacks;

extern State extras_menu_state;
extern Record extras_return_records[4];
extern Callbacks extras_menu_callbacks[];
void libc_copy_bytes(void *, void *, s32);

void extras_restore_menu_state(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        extras_menu_state.rows[i].a = extras_return_records[i].a;
        extras_menu_state.rows[i].b = extras_return_records[i].b;
        extras_menu_state.rows[i].c = extras_return_records[i].c;
        libc_copy_bytes(extras_menu_state.rows[i].data, extras_return_records[i].data, 64);
        extras_menu_state.rows[i].flag = extras_return_records[i].flag;
        extras_menu_state.rows[i].value = extras_return_records[i].value;
        if (extras_return_records[i].active) {
            extras_menu_state.ready = 1;
            extras_menu_state.selected = i;
        }
        extras_menu_callbacks[i].fn();
    }
    if (extras_menu_state.rows[1].value < 10) {
        extras_menu_state.saved = extras_menu_state.rows[1].value;
        extras_menu_state.flag = 1;
    }
}
