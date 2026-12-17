typedef struct {
    void *f00, *f04, *f08, *f0C, *f10;
    s32 (*getButtons)(s32);
    void *f18, *f1C;
    f32 (*getAnalogX)(s32);
    f32 (*getAnalogY)(s32);
} PadFuncs;

extern PadFuncs pad_api;
extern u8 board_scene_state[];

extern void board_pan_toward_tile(u8);
extern s32 board_step_axis_clamped(f32 *p, f32 step, f32 limit);
extern void board_motion_set_float_xy(void *, f32, f32);
extern f32 board_motion_get_float_x(void *);
extern f32 board_motion_get_float_y(void *);
extern void board_get_grid_bounds(u8 *, u8 *, u8 *, u8 *);

void board_pan_from_input(u8 arg0)
{
    u8 x0, x1, y0, y1;
    f32 x, y;
    s32 buttons;
    s32 moved;
    s32 noDigital;
    void *cam;
    s16 left, top, right, bottom;
    f32 step;
    f32 ax, ay;
    f32 zero;

    buttons = pad_api.getButtons(0);
    cam = board_scene_state + 0xA8;
    zero = 0.0f;
    moved = 0;
    noDigital = 1;
    x = board_motion_get_float_x(cam);
    y = board_motion_get_float_y(cam);
    board_get_grid_bounds(&x1, &y1, &x0, &y0);
    left = x0 * 96 - 0xB0;
    top = y0 * 48 - 0x68;
    right = x1 * 96 - 0xB0;
    bottom = y1 * 48 - 0x68;
    step = 4.0f;
    if (buttons & 0x8000) {
        step = 16.0f;
    }
    if (buttons & 0x40) {
        moved = board_step_axis_clamped(&y, step, top);
        noDigital = 0;
    } else if (buttons & 0x10) {
        moved = board_step_axis_clamped(&y, -step, bottom);
        noDigital = 0;
    }
    if (buttons & 0x20) {
        moved = board_step_axis_clamped(&x, step, left);
        noDigital = 0;
    } else if (buttons & 0x80) {
        moved = board_step_axis_clamped(&x, -step, right);
        noDigital = 0;
    }
    if (noDigital) {
        ax = pad_api.getAnalogX(0);
        ay = pad_api.getAnalogY(0);
        step = 16.0f;
        ax = ax * step;
        if (ax < zero) {
            moved = board_step_axis_clamped(&x, ax, right);
        } else if (ax > zero) {
            moved = board_step_axis_clamped(&x, ax, left);
        }
        ay = ay * step;
        if (ay < zero) {
            moved = board_step_axis_clamped(&y, ay, bottom);
        } else if (ay > zero) {
            moved = board_step_axis_clamped(&y, ay, top);
        }
    }
    if (moved == 0 && arg0 < 0x40) {
        board_pan_toward_tile(arg0);
    } else {
        board_motion_set_float_xy(cam, x, y);
    }
}
