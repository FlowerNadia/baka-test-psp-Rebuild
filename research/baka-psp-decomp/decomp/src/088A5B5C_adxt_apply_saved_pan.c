typedef struct {
    char pad[4];
    void *handle;
    char pad2[0x3A];
    s16 pan[2];
} Obj;

extern s32 adxsjd_get_channel_count(void *);
extern void adxt_set_output_pan(Obj *, s32, s32);

void adxt_apply_saved_pan(Obj *a) {
    if (adxsjd_get_channel_count(a->handle) == 1) {
        adxt_set_output_pan(a, 0, a->pan[0]);
    } else {
        adxt_set_output_pan(a, 0, a->pan[0]);
        adxt_set_output_pan(a, 1, a->pan[1]);
    }
}