typedef struct {s32 type,x[3];} IoKind;
typedef s32 (*IoDispatch)(void*,IoKind*,void*);
extern IoDispatch cri_io_device_resolver;extern char D_08952EE8[],D_08952F14[];
s32 cri_io_default_device_resolver(void*,IoKind*,void*);
void cri_report_error(s32,char*,...);void cri_report_error_arg(s32,char*,...);
s32 cri_io_resolve_device(void *path,IoKind *kind,void *io){s32 r;if(!cri_io_device_resolver)r=cri_io_default_device_resolver(path,kind,io);else r=cri_io_device_resolver(path,kind,io);if(r)return r;if(kind->type==-1){cri_report_error_arg(0,D_08952EE8,path);return -1;}if(!io){cri_report_error(0,D_08952F14);return -1;}return 0;}