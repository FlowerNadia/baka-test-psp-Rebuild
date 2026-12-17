extern s32 gum_current_mode;
extern s32 gum_current_matrix;
extern s32 gum_matrix_stacks[][3];
extern s32 gum_matrix_dirty_flags[];
void gum_pop_matrix(void) {
    if (gum_current_matrix != gum_matrix_stacks[gum_current_mode][0]) {
        gum_current_matrix -= 0x40;
        gum_matrix_dirty_flags[gum_current_mode] = 1;
    }
}
