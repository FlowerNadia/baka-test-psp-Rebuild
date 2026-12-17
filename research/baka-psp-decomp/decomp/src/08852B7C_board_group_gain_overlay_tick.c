/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK sound_play_rotating_effect(M2C_UNK);                     /* extern */
M2C_UNK audio_stop_channel(M2C_UNK);                     /* extern */
M2C_UNK group7_anim_configure(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 group7_anim_load_step(void);                        /* extern */
M2C_UNK group7_anim_release();                            /* extern */
s32 group7_anim_advance_or_skip(s32);                    /* extern */
s8 board_find_group_owner(u8);                               /* extern */
s32 board_tile_count();                                /* extern */
s32 board_tile_pixel_x(s32);                             /* extern */
s32 board_tile_pixel_y(s32);                        /* extern */
s32 board_tile_group(s32);                             /* extern */
s32 board_current_player_is_cpu();                                /* extern */
M2C_UNK board_group_gain_overlay_reset(M2C_UNK *);              /* extern */
s32 board_reaction_try_begin(u8, M2C_UNK, s32);                /* extern */
s32 board_dialogue_tick(void);                        /* extern */
M2C_UNK board_dialogue_teardown();                            /* extern */
void *items_get_or_default(M2C_UNK *, u8);                 /* extern */
extern struct { s32 (*fn[22])(void); } scene_api;
extern struct { s32 (*fn[27])(void*,s32,s32); } D_0893C00C;
typedef struct { u8 state,active,pad2,pad3,count,id; u16 timer; s16 x,y; u8 index,padD[3]; struct {s16 x,y;} points[8]; } State52;
extern State52 board_group_gain_overlay_state;
extern struct {u8 pad,active,id;} board_event_overlay_state;

extern u8 board_player_table[];


s32 board_group_gain_overlay_tick(void) {
    s32 temp_5_2;
    s32 temp_17;
    s32 temp_17_2;
    s32 temp_4;
    s32 temp_5;
    s32 var_18;
    s8 var_17;
    u16 temp_4_2;
    u8 temp_18;
    void *temp_19;

    switch (board_group_gain_overlay_state.state) {
    case 0:
        board_event_overlay_state.active = 1;
        board_group_gain_overlay_state.active = 1;
        group7_anim_configure(2, 0x2000, 0, 0);
        board_group_gain_overlay_state.id = (u8) board_event_overlay_state.id;
        board_group_gain_overlay_state.index = board_find_group_owner(board_group_gain_overlay_state.id);
        var_18 = 0;
loop_5:
        if (var_18 < board_tile_count()) {
            temp_17 = var_18 & 0xFF;
            if (board_tile_group(temp_17) == board_group_gain_overlay_state.id) {
                temp_5_2 = board_tile_pixel_x(temp_17) - 0xB0;
                board_group_gain_overlay_state.points[board_group_gain_overlay_state.count].x = temp_5_2;
                board_group_gain_overlay_state.points[board_group_gain_overlay_state.count].y = (s16) (board_tile_pixel_y(temp_17) - 6);
                board_group_gain_overlay_state.count = (u8) (board_group_gain_overlay_state.count + 1);
            }
            var_18 += 1;
            goto loop_5;
        }
        sound_play_rotating_effect(0x1B);
        scene_api.fn[9]();
        board_group_gain_overlay_state.state = 1U;
        break;
    case 1:
        if (group7_anim_load_step() != 0) {
            board_group_gain_overlay_state.state = 2;
        }
        break;
    case 2:
        temp_17_2 = group7_anim_advance_or_skip(0) & 0xFF;
        if (((temp_17_2 + D_0893C00C.fn[19]((u8*)&board_group_gain_overlay_state + 8, 4, 0)) & 0xFF) >= 2) {
            temp_17_2 = 3;
            audio_stop_channel(3);
            group7_anim_release();
            group7_anim_configure(0, 0, 0, 0);
            scene_api.fn[8]();
            board_group_gain_overlay_state.state = temp_17_2;
        }
        break;
    case 3:
        board_group_gain_overlay_state.state = 4;
        break;
    case 4:
        if (++board_group_gain_overlay_state.timer >= 0x3C) {
            board_group_gain_overlay_state.timer = 0;
            board_group_gain_overlay_state.state = 5;
        }
        break;
    case 5:
        if (D_0893C00C.fn[18]((u8*)&board_group_gain_overlay_state + 0xA, 4, 0x40) != 0) {
            board_group_gain_overlay_state.state = 6;
        }
        break;
    case 6:
        var_17 = 8;
        temp_18 = M2C_FIELD(items_get_or_default(board_player_table, board_group_gain_overlay_state.index), u8 *, 9);
        if (board_reaction_try_begin(temp_18, 0x25, board_current_player_is_cpu()) != 0) {
            var_17 = 7;
        }
        board_group_gain_overlay_state.state = var_17;
        break;
    case 7:
        if (board_dialogue_tick() != 0) {
            board_dialogue_teardown();
            board_group_gain_overlay_state.state = 8;
        }
        break;
    default:
        board_event_overlay_state.active=0;
        board_group_gain_overlay_reset((void*)&board_event_overlay_state);
        return 1;
    }
    return 0;
}
