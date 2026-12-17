typedef struct {
    s32 handle;
    u8 pad04[48];
    u16 id;
    u16 pad36;
    s16 number;
    u8 pad3A[2];
    u8 flag, active;
    u8 pad3E[6];
} ARec;
typedef struct {
    ARec rec[12];
    struct {
        u8 pad[42];
        u16 count;
    } *info;
} ATable;
extern ATable audio_manager;
s32 acs_api_sound_get_active_adxt(s32);
s32 adxt_IsCompleted(s32);

s32 audio_channel_is_playing(u8 a) {
    volatile ARec *p;
    if (a < 12) {
        p = (volatile ARec *)((u8 *)&audio_manager + a * 68);
        if (!p->active) goto fail;
        goto active;
    } else {
        invalid: return 1;
    }
active:
    if (p->number < -959) goto fail;
    if (!p->flag) goto fail;
    goto ok;
fail:
    return 1;
ok:
    return adxt_IsCompleted(acs_api_sound_get_active_adxt(p->handle)) == 0;
}
