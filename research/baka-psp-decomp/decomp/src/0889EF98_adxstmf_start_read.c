typedef struct { u8 pad0; volatile s8 state; s8 f2; u8 pad3[0x15]; s32 f18; u8 pad1c[0xC]; s32 f28; s32 f2c; u8 pad30[8]; volatile s32 f38; u8 pad3c[0xF]; s8 f4b; u8 pad4c[4]; s32 f50; u8 pad54[0xC]; s32 f60; } S;
extern void adxstmf_enter_noop(void),adxstmf_lock(void),adxstmf_unlock(void),adxstmf_leave_noop(void);
s32 adxstmf_start_read(S *a){
    s32 old;
    adxstmf_enter_noop(); adxstmf_lock();
    old = a->f18;
    a->f38 = 0;
    a->f50 = 0;
    if (!old) { a->state = 3; } else { a->state = 2; }
    a->f60 = 0xfffff;
    a->f4b = 1;
    a->f28 = 0;
    a->f2c = 0;
    a->f2 = 0;
    adxstmf_unlock(); adxstmf_leave_noop();
    return 1;
}