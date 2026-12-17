extern char D_08953B98[];
s32 cri_read_job_get_result_size(s32);
void cri_report_error_code(s32, char *, s32);
typedef struct {
    char pad[0x90];
    s32 handle;
    char pad94[8];
    s32 active;
} FileObj;

s32 cri_loader_get_result_size(FileObj *p, s32 *out) {
    s32 local;
    if (!out) {
        out = &local;
    }
    *out = -1;
    switch (p == 0) {
        case 1:
            cri_report_error_code(0, D_08953B98, -2);
            return -2;
        default:
            if (p->active == 0) {
                *out = 0;
            } else {
                *out = cri_read_job_get_result_size(p->handle);
            }
            return 0;
    }
}
