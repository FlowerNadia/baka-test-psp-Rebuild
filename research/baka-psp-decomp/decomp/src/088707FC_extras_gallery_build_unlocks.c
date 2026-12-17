extern u16 extras_gallery_image_ids[1][20][12];
extern u16 extras_gallery_unlocked_images[1][20][12];
extern u8 extras_gallery_owned_counts[1][20];
extern u8 extras_gallery_possible_counts[1][20];

typedef struct {
    u8 p0[0x31];
    u8 groups;
    u8 percent;
    u8 p33[3];
    u16 total;
    u8 p38[0x40];
    s16 rows[32];
    s16 pages[32];
    u8 rates[16];
    u8 owned[16];
} State707;

extern State707 extras_menu_state;
extern s32 event_hook_query(s32, u16);
extern void extras_init_gallery_controls(void);

void extras_gallery_build_unlocks(void) {
    s32 group, row, k;
    u8 index;
    u16 possibleCount, ownedCount;
    u16 totalPossible = 0;
    u16 totalOwned = 0;

    for (group = 0; group < 1; group++) {
        possibleCount = 0;
        ownedCount = 0;
        extras_menu_state.rows[group] = 0;

        for (row = 0; row < 20; row++) {
            extras_gallery_possible_counts[group][row] = 0;
            extras_gallery_owned_counts[group][row] = 0;
            index = 0;

            for (k = 0; k < 12; k++) {
                extras_gallery_unlocked_images[group][row][k] = 0xFFFE;
                if (extras_gallery_image_ids[group][row][k] < 86) {
                    extras_gallery_unlocked_images[group][row][index] = 0xFFFF;
                    if (event_hook_query(1, extras_gallery_image_ids[group][row][k])) {
                        extras_gallery_unlocked_images[group][row][index] = extras_gallery_image_ids[group][row][k];
                        extras_gallery_owned_counts[group][row]++;
                        index++;
                        ownedCount++;
                    }
                    extras_gallery_possible_counts[group][row]++;
                    possibleCount++;
                }
            }

            if (extras_gallery_possible_counts[group][row] > 0) {
                extras_menu_state.rows[group]++;
            }
        }

        totalOwned += ownedCount;
        totalPossible += possibleCount;
        extras_menu_state.groups++;
        extras_menu_state.pages[group] = (((extras_menu_state.rows[group] + 4) / 5) * 5) / 5;
        extras_menu_state.rates[group] = (ownedCount * 100) / possibleCount;
        extras_menu_state.owned[group] = ownedCount;
    }

    extras_menu_state.total = totalOwned;
    extras_menu_state.percent = (totalOwned * 100) / totalPossible;
    extras_init_gallery_controls();
}