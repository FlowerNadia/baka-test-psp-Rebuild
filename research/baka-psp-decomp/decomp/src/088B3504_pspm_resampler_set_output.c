typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 pad[5];
    void *handle;
} Obj3504;

extern void rcv_set_output_sj(void *);

void pspm_resampler_set_output(Obj3504 *arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (__builtin_expect(arg1 != 0, 1)) {
            rcv_set_output_sj(arg0->handle);
            arg0->unk8 = arg1;
        }
    }
}
