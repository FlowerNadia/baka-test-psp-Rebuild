typedef struct {
    s16 cur_x;      /* 0x00 (0x95C) */
    s16 cur_y;      /* 0x02 (0x95E) */
    u8 pad04[0x14];
    s16 dst_x;      /* 0x18 (0x974) */
    s16 dst_y;      /* 0x1A (0x976) */
    u8 pad1C[0x14];
    s16 dur_x;      /* 0x30 (0x98C) */
    s16 elapsed_x;  /* 0x32 (0x98E) */
    s16 dur_y;      /* 0x34 (0x990) */
    s16 elapsed_y;  /* 0x36 (0x992) */
    u8 pad38[0x28];
    s8 x_mode : 4;  /* 0x60 (0x9BC) */
    s8 y_mode : 4;
    u8 pad61;
    u16 state;      /* 0x62 (0x9BE) */
    u8 pad64[4];
} Entry;            /* sizeof == 0x68 */

typedef struct {
    u8 head[0x95C];
    Entry entries[7];
} Manager;

extern Manager dialogue_script_state;

void script_position_one_slot(u16 id, u8 relative, u8 animate, s16 x, s16 y, u16 duration) {
    if (id < 7) {
        if (!relative) {
            if (animate) {
                dialogue_script_state.entries[id].dst_x = x;
                dialogue_script_state.entries[id].dst_y = y;
                dialogue_script_state.entries[id].elapsed_x = 0;
                dialogue_script_state.entries[id].elapsed_y = 0;
                dialogue_script_state.entries[id].dur_x = duration;
                dialogue_script_state.entries[id].dur_y = duration;
                dialogue_script_state.entries[id].x_mode = 0;
                dialogue_script_state.entries[id].y_mode = 0;
                dialogue_script_state.entries[id].state |= 3;
                return;
            }
            dialogue_script_state.entries[id].cur_x = x;
            dialogue_script_state.entries[id].cur_y = y;
            return;
        }
        if (!animate) {
            dialogue_script_state.entries[id].cur_x += x;
            dialogue_script_state.entries[id].cur_y += y;
            return;
        }
        if (x) {
            dialogue_script_state.entries[id].dst_x = dialogue_script_state.entries[id].cur_x + x;
            dialogue_script_state.entries[id].elapsed_x = 0;
            dialogue_script_state.entries[id].dur_x = duration;
            dialogue_script_state.entries[id].x_mode = 0;
            dialogue_script_state.entries[id].state |= 1;
        }
        if (y) {
            dialogue_script_state.entries[id].dst_y = dialogue_script_state.entries[id].cur_y + y;
            dialogue_script_state.entries[id].elapsed_y = 0;
            dialogue_script_state.entries[id].dur_y = duration;
            dialogue_script_state.entries[id].y_mode = 0;
            dialogue_script_state.entries[id].state |= 2;
        }
    }
}
