typedef struct {
    u32 state;
    s32 unk;
    u32 index;
} Obj5;

extern s32 window_scale_steps[];
extern void window_scale_grid_about_pivot(Obj5 *, s32);
extern void window_draw_nine_slice(Obj5 *, s32);

void window_step_and_draw(Obj5 *a, s32 b) {
    if (a != NULL) {
        switch (a->state) {
            case 4:
                break;
            case 0:
            case 3:
                return;
            case 1:
                window_scale_grid_about_pivot(a, window_scale_steps[a->index]);
                a->index++;
                if (a->index >= 12) {
                    a->state = 4;
                }
                break;
            case 2:
                window_scale_grid_about_pivot(a, window_scale_steps[a->index]);
                a->index--;
                if (a->index == 0) {
                    a->state = 0;
                }
                break;
            default:
                break;
        }
        window_draw_nine_slice(a, b);
    }
}
