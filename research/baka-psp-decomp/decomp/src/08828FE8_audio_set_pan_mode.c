typedef struct {
    s32 handle;
    u8 pad[0x34];
    s16 value;
    u8 pad3A[2];
    u8 mode;
    u8 pad3D[2];
    volatile u8 flag;
    u8 tail[4];
} Audio;
typedef struct {
    s32 a, kind;
    u8 tail[0x24];
} Config;
extern Audio audio_manager[];
extern Config audio_channel_configs[];
extern s16 audio_lookup_channel_volume(s32, u8);
extern void mute_audio_slot_voices(s32);
extern void adxt_set_force_center_pan(u8);
extern void acs_set_output_volume(s32, s32, s32);

static inline void apply(u8 i, s16 v) {
    if (i < 12 && v >= -960 && v <= 0) {
        acs_set_output_volume(((Audio *)((u32)audio_manager + (u32)i * 68))->handle, v, v);
    }
}

void audio_set_pan_mode(u8 mode) {
    s32 i;
    if (mode >= 2) {
        return;
    }
    for (i = 0; i < 12; i++) {
        if (audio_channel_configs[i].kind == 2) {
            audio_manager[i].flag = (mode == 1);
            audio_manager[i].value = audio_lookup_channel_volume((u8)i, audio_manager[i].mode);
            mute_audio_slot_voices((u8)i);
            apply((u8)i, audio_manager[i].value);
        }
    }
    adxt_set_force_center_pan(audio_manager[0].flag);
}