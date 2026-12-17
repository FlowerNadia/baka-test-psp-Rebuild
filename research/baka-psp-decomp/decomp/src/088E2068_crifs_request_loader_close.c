typedef struct {
    s8 valid;
    u8 pad1;
    s8 stopped;
    u8 pad3;
    void *handle;
    s64 position;
    s32 count;
} StreamHandle;

extern char D_0895188C[];
extern char D_0895189C[];
extern void cri_loader_get_status(void *, s32 *);
extern void cri_loader_set_auto_close(void *, s32);
extern void cri_loader_cancel(void *);
extern s32 cri_loader_read_range(void *, s64, s64, s32, s64);
extern void cri_report_error(s32, char *, s32);
extern void cri_report_error_code(s32, char *, s32);

s32 crifs_request_loader_close(StreamHandle *p) {
    s32 status;

    if (!p) {
        cri_report_error_code(0, D_0895188C, -2);
        return -1;
    }
    if (!p->valid) {
        cri_report_error(0, D_0895189C, -2);
        return -1;
    }
    if (!p->handle) {
        return 0;
    }
    cri_loader_get_status(p->handle, &status);
    if (status == 1) {
        cri_loader_cancel(p->handle);
        return -1;
    }
    cri_loader_set_auto_close(p->handle, 1);
    cri_loader_read_range(p->handle, 0, 0, 0, 0);
    p->stopped = 1;
    p->position = -1;
    p->count = -1;
    return 0;
}
