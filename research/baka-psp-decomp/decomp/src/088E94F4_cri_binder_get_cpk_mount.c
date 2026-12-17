typedef struct Binder {char pad[0x18];s32 kind;char pad1c[0x20];u32 data;} Binder;
extern char cri_binder_err_non_cpk_mount_request[];extern void cri_report_error(s32,const char*);
s32 cri_binder_get_cpk_mount(Binder*a){if(__builtin_expect(a->kind==4,1))return a->data+32;cri_report_error(0,cri_binder_err_non_cpk_mount_request);return 0;}