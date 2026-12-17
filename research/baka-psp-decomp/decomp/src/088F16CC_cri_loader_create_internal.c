typedef struct Loader {s32 pool;void*data;s32 size;u8 padC[0x1C];u8 work[0x68];void*handle;u8 pad94[0x23];u8 b7,b8;} Loader;
extern s32 cri_loader_initialized,cri_loader_primary_pool,cri_loader_secondary_pool,cri_loader_path_capacity;
extern char D_08953670[],D_089536C4[],D_089536D0[],D_0895372C[];
Loader*handle_manager_alloc(s32,s32);void* cri_read_job_init(void*);void cri_read_job_set_event_callback(void*,void(*)(void),Loader*);void cri_loader_forward_job_event(void);void cri_loader_destroy(Loader*);void cri_report_error_code(void*,char*,s32);void cri_report_error(s32,char*);
s32 cri_loader_create_internal(s32*out,s32 mode){s32 pool;Loader*p;void*h;s32 data;
if(!out){cri_report_error_code(out,D_0895372C,-2);return -2;}
*out=0;
if(!cri_loader_initialized){cri_report_error(0,D_08953670);return -1;}
if(!mode)pool=cri_loader_primary_pool;else pool=cri_loader_secondary_pool;
p=handle_manager_alloc(pool,0);
if(!p){cri_report_error(0,D_089536D0);return -1;}
h=cri_read_job_init(p->work);
p->handle=h;
data=(s32)((u8*)p+0x128);
if(!h){cri_report_error_code(0,D_089536C4,-3);cri_loader_destroy(p);return -3;}
((s32*)p)[1]=data;((s32*)p)[0]=pool;((s32*)p)[2]=cri_loader_path_capacity;p->b7=1;p->b8=1;
cri_read_job_set_event_callback(h,cri_loader_forward_job_event,p);*out=(s32)p;return 0;
}