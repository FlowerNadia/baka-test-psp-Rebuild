typedef struct{u8 pad[0x90];void*handle;} O;
extern char D_08953BF8[];
extern void cri_report_error_code(s32,const char*,s32),cri_read_job_set_chunk_size(void*,s32);
s32 cri_loader_set_chunk_size(O*p,s64 n){switch(p!=0){case 0:{cri_report_error_code(0,D_08953BF8,-2);return -2;}default:break;}cri_read_job_set_chunk_size(p->handle,n);return 0;}