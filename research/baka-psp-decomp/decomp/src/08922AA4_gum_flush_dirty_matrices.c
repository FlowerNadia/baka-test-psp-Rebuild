typedef struct { u32 a, b; s32 value; } SyncSlot;
extern s32 gum_current_mode, gum_current_matrix, gum_matrix_dirty_flags[4];
extern SyncSlot gum_matrix_stacks[4];
extern void gu_set_matrix(s32, s32);
void gum_flush_dirty_matrices(void) {
    SyncSlot *base = gum_matrix_stacks;
    s32 i = 0;
    s32 *flag = gum_matrix_dirty_flags;
    s32 *slot = &base[0].value;
    do {
        if (*flag) {
            SyncSlot *selected = (SyncSlot *)(gum_current_mode * 12 + (u32)base);
            s32 value;
            selected->value = gum_current_matrix;
            value = *slot;
            if (value) {
                gu_set_matrix(i, value);
            }
            *flag = 0;
        }
        i++;
        flag++;
        slot += 3;
    } while (i < 4);
}