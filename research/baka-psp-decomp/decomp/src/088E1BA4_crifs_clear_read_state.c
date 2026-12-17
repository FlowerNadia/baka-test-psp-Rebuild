typedef struct {s8 valid,state;u16 pad;s32 handle;} FileState;
extern void cri_loader_get_status(s32,void*,s32);
extern void cri_report_error_code(s32,const char*,...);
extern const char D_08951750[];
void crifs_clear_read_state(FileState*p){char buf[16];if(!p){cri_report_error_code(0,D_08951750,-2);return;}cri_loader_get_status(p->handle,buf,-2);p->state=0;}