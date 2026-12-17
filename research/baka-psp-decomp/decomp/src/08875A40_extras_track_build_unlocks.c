extern u16 D_0893FD78[],track_slot_values[];
extern s32 event_hook_query(s32,u16);
extern void extras_init_track_controls(void);
typedef struct {
    u8 pad0[0x185];
    u8 mode;
    u8 percent;
    u8 pad1[3];
    u16 count;
    u8 pad2[0x40];
    u16 a;
    u8 pad3[0x3e];
    u16 b;
    u8 pad4[0x3e];
    u8 copy;
} UI;
extern UI extras_menu_state;

void extras_track_build_unlocks(void) {
    u16 n;
    s32 i;
    u16 *p, *out;
    n = 0;
    i = 0;
    u16 missing = 65534;
    out = track_slot_values;
    p = D_0893FD78;
    do {
        track_slot_values[i] = missing;
        u16 x = D_0893FD78[i];
        if (x < 10) {
            track_slot_values[i] = 65535;
            if (event_hook_query(4, x)) {
                track_slot_values[i] = D_0893FD78[i];
                n++;
            }
        }
        i++;
    } while (i < 10);
    {
        s32 ten = 10;
        UI *ui = &extras_menu_state;
        ui->mode = 1;
        ui->a = ten;
        ui->b = 10;
        ui->count = n;
        ui->percent = n * 100 / ten;
        ui->copy = ui->percent;
        extras_init_track_controls();
    }
}
