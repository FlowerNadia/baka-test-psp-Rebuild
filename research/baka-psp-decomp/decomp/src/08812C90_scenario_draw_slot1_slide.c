typedef struct {u8 pad[0x19c];s16 x,y;u8 pad1a0[8];u8 dir,speed;s16 pos,limit,total;} ScrollC90;
extern ScrollC90 dialogue_script_state;extern u8 scenario_modes[];
extern s8 D_08930AF0[],D_08930AF4[];extern u16 D_08930AE0[4][2];
s32 slot_get_target_image_id(u8);s32 slot_get_current_image_id(u8);s32 slot_get_selected_bank(u8);void slot_draw_image_layer(s32,s32,s32,s16,s16);
s32 msg_is_skip_mode(void);s32 msg_is_fast_forward(void);void script_op_slot1_wait_reset(s32);

void scenario_draw_slot1_slide(s32 arg) {
    s32 id = arg & 255;
    s32 image, current, flip;
    s16 amount, rx, ry, over, maximum, stepx, stepy;
    s32 dx, dy;
    u8 dir;
    arg = slot_get_target_image_id(1);
    dx = 65535;
    if (arg != dx && slot_get_current_image_id(1) != dx) {
        current = slot_get_selected_bank(1) & 255;
        amount = dialogue_script_state.pos;
        if (!amount) {
            image = current & 255;
            dialogue_script_state.x = 0;
            dialogue_script_state.y = 0;
            slot_draw_image_layer(id, image, 255, dialogue_script_state.x, dialogue_script_state.y);
        } else {
            maximum = dialogue_script_state.limit;
            flip = (current ^ 1) & 255;
            dir = dialogue_script_state.dir;
            dx = D_08930AF0[dir];
            dy = D_08930AF4[dir];
            image = current & 255;

            if (amount >= maximum) amount = maximum;
            stepx = dx * amount;
            stepy = dy * amount;
            dialogue_script_state.x += stepx;
            dialogue_script_state.y += stepy;
            if (dir < 2) {
                over = dialogue_script_state.x - dx * dialogue_script_state.total;
                rx = over;
                ry = dialogue_script_state.y;
                dx = 0;
            } else {
                over = dialogue_script_state.y - dy * dialogue_script_state.total;
                ry = over;
                rx = dialogue_script_state.x;
                dx = 1;
            }
            if ((dir == 1 && over < 0) || (dir == 0 && over > 0)) {
                dialogue_script_state.x -= over;
                rx = 0;
            }
            if (dir == 3) {
                if (over >= 0) goto check2;
                goto clampY;
            }
        check2:
            if (dir == 2 && over > 0) {
            clampY:
                dialogue_script_state.y -= over;
                ry = 0;
            }
            slot_draw_image_layer(id, flip, 255, dialogue_script_state.x, dialogue_script_state.y);
            dialogue_script_state.x = rx;
            dialogue_script_state.y = ry;
            slot_draw_image_layer(id, image, 255, dialogue_script_state.x, dialogue_script_state.y);
            dialogue_script_state.x = 0;
            dialogue_script_state.y = 0;
            if (!scenario_modes[3]) {
                s32 fast = msg_is_skip_mode();
                s16 next = dialogue_script_state.pos;
                s32 byteOffset = dx * 2;
                if (fast) next += ((u16 *)(byteOffset + (u32)D_08930AE0))[4];
                else if (msg_is_fast_forward()) {
                    s32 add = D_08930AE0[2][dx];
                    add &= 65535;
                    next += add;
                } else {
                    s32 offset = dialogue_script_state.speed * 4 + byteOffset;
                    s32 add = *(u16 *)(offset + (u32)D_08930AE0);
                    add &= 65535;
                    next += add;
                }
                dialogue_script_state.pos = next;
            }
            if (dialogue_script_state.pos >= dialogue_script_state.limit) {
                dialogue_script_state.pos = 0;
                script_op_slot1_wait_reset(0);
            }
        }
    }
}