typedef struct {
    union {
        u32 word;
        struct {
            s8 b0, state, b2, b3;
        } bytes;
    } u;
    s32 pad4;
    void *handle;
    u8 padc[0x3d];
    s8 f49, f4a, f4b, f4c, f4d;
} Obj6;

extern void adxstmf_lock(void);
extern void adxstmf_unlock(void);
extern void cvfs_file_command_501(void *);

void adxstmf_request_stop(Obj6 *p) {
    adxstmf_lock();
    if (p->u.bytes.state == 2) {
        cvfs_file_command_501(p->handle);
    }
    if ((p->u.word & 0xffff00) == 0x10200) {
        p->f4c = 1;
        if (p->f4b == 1) {
            p->f4b = 0;
        }
    } else {
        p->u.bytes.state = 1;
    }
    adxstmf_unlock();
}
