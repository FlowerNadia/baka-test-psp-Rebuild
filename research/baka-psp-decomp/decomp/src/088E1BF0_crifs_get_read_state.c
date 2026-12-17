typedef struct {s8 valid,state;u16 pad;s32 handle;} FileState;
extern void cri_report_error_code(s32,const char*,...);
extern void cri_report_error(s32,const char*);
extern const char D_0895175C[],D_08951768[];
s32 crifs_get_read_state(FileState*p){if(!p){cri_report_error_code(0,D_0895175C,-2);return 0;}if(!p->valid){cri_report_error(0,D_08951768);return 0;}return p->state;}