extern u8 audio_manager[];
extern void acs_set_output_volume(s32, s32);

static inline void setParam(s32 v, s32 n) {
    volatile s32 *p;
    s32 i = n & 0xFF;
    s16 value = v;
    if (i < 12 && value >= -960 && value <= 0) {
        p = (s32 *)((u32)audio_manager + ((i << 6) + (i << 2)));
        acs_set_output_volume(*p, value);
    }
}

void audio_apply_channel_volume(u8 n, s16 v) {
    setParam(v, n);
}
