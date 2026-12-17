typedef struct {
    u8 pad[0x90];
    s32 loader, p94, p98, state;
    u8 padA0[0x60];
    s32 value;
} Obj2C7C;

extern void cri_decode_device_enqueue(s32, void *);
extern void cri_loader_invoke_completion_callback(void *);
extern void cri_loader_set_state_atomic(void *, s32);
extern void cri_read_job_step(s32);
extern void cri_read_device_enqueue(s32, void *);
extern void cri_report_error(s32, void *);
extern void cri_thread_delay_ms(s32);
extern s32 cri_loader_try_retry(void *);
extern s32 cri_read_job_is_read_pending(s32);
extern s32 cri_read_job_get_io_handle(s32);
extern s32 cri_atomic_exchange_s32(void *, s32);
extern u32 cri_read_job_get_state(s32);
extern char D_08953B30[];

s32 cri_loader_process_job(Obj2C7C *o) {
    s32 state, code, flag1, flag2;
    void *lock;

    if (o->state != 1) {
        return 2;
    }
    lock = (u8 *)o + 0xB0;
    if (cri_atomic_exchange_s32(lock, 1) == 1) {
        cri_thread_delay_ms(1);
        return 0;
    }
    state = 1;
    flag1 = 0;
    flag2 = 0;
    cri_read_job_step(o->loader);
    switch (cri_read_job_get_state(o->loader)) {
        case 0:
            state = 0;
            code = 2;
            break;
        case 1:
            code = 0;
            break;
        case 2:
            code = (cri_read_job_is_read_pending(o->loader) == 1);
            break;
        case 3:
            code = 0;
            break;
        case 4:
            flag1 = 1;
            code = 2;
            break;
        case 5:
            flag1 = 1;
            code = 2;
            break;
        case 6:
            state = 2;
            code = 2;
            break;
        case 7:
            state = 3;
            code = 2;
            break;
        default:
            cri_report_error(0, D_08953B30);
            state = 3;
            code = 2;
            break;
    }
    if (state == 3) {
        flag2 = cri_loader_try_retry(o);
        if (flag2) {
            state = 1;
        }
    }
    if (state != 1) {
        o->value = cri_read_job_get_io_handle(o->loader);
    }
    cri_loader_set_state_atomic(o, state);
    if (flag1) {
        cri_decode_device_enqueue(o->p98, (u8 *)o + 12);
    } else if (flag2) {
        cri_read_device_enqueue(o->p94, (u8 *)o + 12);
    } else if (state != 1) {
        cri_loader_invoke_completion_callback(o);
    }
    cri_atomic_exchange_s32(lock, 0);
    return code;
}