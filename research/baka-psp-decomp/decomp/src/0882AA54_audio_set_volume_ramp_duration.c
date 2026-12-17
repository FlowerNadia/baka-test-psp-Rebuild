extern u8 audio_manager[];
extern void acs_api_sound_set_volume_ramp_duration(s32, s32);

void audio_set_volume_ramp_duration(u8 a, s32 b) {
    volatile s32 *p;
    if (a < 12) {
        p = (s32 *)((u32)audio_manager + ((a << 6) + (a << 2)));
        acs_api_sound_set_volume_ramp_duration(*p, b);
    }
}
