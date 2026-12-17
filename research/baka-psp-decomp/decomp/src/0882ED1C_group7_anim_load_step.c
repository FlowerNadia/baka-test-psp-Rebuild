typedef struct {u16 index;u8 state;u8 p3[5];s32 size;u8 pc[4];void *buf;u8 rest[64];} LoadED;
typedef struct {u8 p[16];u16 id;u16 p12;u16 effect;u8 rest[18];} RecED;
typedef struct {u16 a,b;} SizeED;
extern LoadED group7_anim_state;
extern RecED group7_anim_configs[];
extern SizeED asset_group7_sector_table[];
extern void *(*game_heap_api[])(s32,s32);
extern void voice_play_channel3_cue(u16,u8);
extern s32 audio_channel_is_playing(s32);
extern void audio_pause_channel(s32,s32);
extern s32 asset_load_group7_step(u16);
extern s32 group7_anim_load_from_buffer(void);
extern void group7_anim_apply_render_flags(void);
extern void group7_anim_apply_playback_mode(void);
extern void group7_anim_apply_flag_100(void);
extern void group7_anim_compute_scale(void);

s32 group7_anim_load_step(void) {
    if (group7_anim_state.index >= 6) {
        group7_anim_state.index = 0;
    }
    switch (group7_anim_state.state) {
    case 0:
        if (group7_anim_configs[group7_anim_state.index].effect < 22) {
            voice_play_channel3_cue(group7_anim_configs[group7_anim_state.index].effect, 0);
            audio_pause_channel(3, 1);
        }
        group7_anim_state.state++;
        break;
    case 1:
        group7_anim_state.buf = game_heap_api[1](0x120000, 1);
        group7_anim_state.state++;
        break;
    case 2:
        if (asset_load_group7_step(group7_anim_configs[group7_anim_state.index].id)) {
            group7_anim_state.state++;
            group7_anim_state.size = asset_group7_sector_table[group7_anim_configs[group7_anim_state.index].id].b << 11;
        }
        break;
    case 3:
        if (group7_anim_load_from_buffer()) {
            group7_anim_state.state++;
            group7_anim_apply_render_flags();
            group7_anim_apply_playback_mode();
            group7_anim_apply_flag_100();
            group7_anim_compute_scale();
        }
        break;
    case 4:
        if (group7_anim_configs[group7_anim_state.index].effect < 22) {
            if (audio_channel_is_playing(3)) {
                audio_pause_channel(3, 0);
                group7_anim_state.state++;
            }
        } else {
            group7_anim_state.state++;
        }
        break;
    default:
        group7_anim_state.state = 0;
        return 1;
    }
    return 0;
}