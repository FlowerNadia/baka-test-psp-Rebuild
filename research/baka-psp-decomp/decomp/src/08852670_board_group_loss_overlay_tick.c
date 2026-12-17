typedef struct {
    s16 x;
    s16 y;
} Pt526;

typedef struct {
    u8 state;
    u8 active;
    u8 pad2;
    u8 pad3;
    u8 count;
    u8 id;
    u16 timer;
    s16 input8;
    s16 inputA;
    u8 value;
    u8 padD[3];
    Pt526 points[8];
} S526;

typedef struct {
    s32 (*fn[22])(void);
} Ops526;

typedef struct {
    s32 (*fn[27])(void *, s32, s32);
} Input526;

typedef struct {
    u8 pad;
    u8 active;
    u8 id;
    u8 pad3;
    s32 value;
} Req526;

extern S526 board_group_loss_overlay_state;
extern Req526 board_event_overlay_state;
extern Ops526 scene_api;
extern Input526 D_0893C00C;

void group7_anim_configure(s32, s32, s32, s32);
void sound_play_rotating_effect(s32);
void audio_stop_channel(s32);
void group7_anim_release(void);
void board_group_loss_overlay_reset(void);
void board_dialogue_teardown(void);
s32 group7_anim_load_step(void);
s32 group7_anim_advance_or_skip(s32);
s32 board_tile_count(void);
s32 board_tile_group(u8);
s32 board_tile_pixel_x(u8);
s32 board_tile_pixel_y(u8);
s32 board_current_player_is_cpu(void);
s32 board_reaction_try_begin(u8, s32, s32);
s32 board_dialogue_tick(void);

s32 board_group_loss_overlay_tick(void) {
    s32 i = 0;
    u8 id;
    u8 a;
    u8 next;
    u8 value;

    switch (board_group_loss_overlay_state.state) {
    case 0:
        board_event_overlay_state.active = 1;
        board_group_loss_overlay_state.active = 1;
        group7_anim_configure(3, 8192, 0, 0);
        board_group_loss_overlay_state.id = board_event_overlay_state.id;
        board_group_loss_overlay_state.value = board_event_overlay_state.value;
        for (i = 0; i < board_tile_count(); i++) {
            id = i;
            if (board_tile_group(id) == board_group_loss_overlay_state.id) {
                board_group_loss_overlay_state.points[board_group_loss_overlay_state.count].x = board_tile_pixel_x(id) - 176;
                board_group_loss_overlay_state.points[board_group_loss_overlay_state.count].y = board_tile_pixel_y(id) - 6;
                board_group_loss_overlay_state.count++;
            }
        }
        sound_play_rotating_effect(26);
        scene_api.fn[9]();
        board_group_loss_overlay_state.state = 1;
        break;
    case 1:
        if (group7_anim_load_step()) {
            board_group_loss_overlay_state.state = 2;
        }
        break;
    case 2:
        a = group7_anim_advance_or_skip(0);
        if ((u8)(a + D_0893C00C.fn[19](&board_group_loss_overlay_state.input8, 4, 0)) >= 2) {
            a = 3;
            audio_stop_channel(3);
            group7_anim_release();
            group7_anim_configure(0, 0, 0, 0);
            scene_api.fn[8]();
            board_group_loss_overlay_state.state = a;
        }
        break;
    case 3:
        board_group_loss_overlay_state.state = 4;
        break;
    case 4:
        if (++board_group_loss_overlay_state.timer >= 60) {
            board_group_loss_overlay_state.timer = 0;
            board_group_loss_overlay_state.state = 5;
        }
        break;
    case 5:
        if (D_0893C00C.fn[18](&board_group_loss_overlay_state.inputA, 4, 64)) {
            board_group_loss_overlay_state.state = 6;
        }
        break;
    case 6:
        next = 8;
        value = board_group_loss_overlay_state.value;
        if (board_reaction_try_begin(value, 38, board_current_player_is_cpu())) {
            next = 7;
        }
        board_group_loss_overlay_state.state = next;
        break;
    case 7:
        if (board_dialogue_tick()) {
            board_dialogue_teardown();
            board_group_loss_overlay_state.state = 8;
        }
        break;
    default:
        board_event_overlay_state.active = 0;
        board_group_loss_overlay_reset();
        return 1;
    }
    return 0;
}
