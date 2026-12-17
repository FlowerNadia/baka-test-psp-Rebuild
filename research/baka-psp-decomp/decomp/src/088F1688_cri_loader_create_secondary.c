extern s32 cri_loader_create_internal(void*,s32);
void cri_loader_create_secondary(void*p){cri_loader_create_internal(p,1);}
extern void *cri_ms_file_slots[10];extern char D_08953584[];
void cri_report_error(s32,char*);
void cri_ms_register_file(void*a){s32 i;for(i=0;i<10;i++){if(!cri_ms_file_slots[i]){cri_ms_file_slots[i]=a;break;}}if(i>=10)cri_report_error(0,D_08953584);}
extern s32 cri_read_job_default_chunk_size;extern void memset(void*,s32,u32);
void*cri_read_job_init(void*p){memset(p,0,0x68);*(s32*)((u8*)p+0x3c)=cri_read_job_default_chunk_size;return p;}
s32 cri_io_get_size(u8*a,s32 b,s64*c){s32(*cb)(s32,s64*);s32 r=-1;*c=-1;cb=(void*)*(s32*)(a+0x14);if(cb)r=cb(b,c);return r;}