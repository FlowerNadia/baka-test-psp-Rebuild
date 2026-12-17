extern char D_08953C04[];extern void cri_report_error_code(s32,char*,s32);extern void cri_read_job_set_open_mode(void*,u8);
s32 cri_loader_set_open_mode(void*p,u8 b){if(!p){cri_report_error_code(0,D_08953C04,-2);return -2;}cri_read_job_set_open_mode(*(void**)((u8*)p+0x90),b);return 0;}
s32 handle_manager_work_size(s32 a,s32 b){return ((a+7)/8*8)*b+((b+7)/8*8)+112;}
typedef struct {s32 size,count,used,x;char *data;s8 *flags;void*list;} HM;
extern char D_0895463C[],D_089546E8[];extern char *D_08AE7A10;extern void *cri_memset(void*,s32,s32);extern void *cri_cs_create_lwmutex(void*,s32);extern void cri_report_error(s32,char*);
HM*handle_manager_create(s32 size,s32 n,void*buf,s32 bytes){HM*p=(HM*)(((u32)buf+7)&~7);void *list;s32 stride;char*data;D_08AE7A10=D_0895463C;cri_memset(buf,0,bytes);list=cri_cs_create_lwmutex((char*)p+28,72);stride=(size+7)/8*8;data=(char*)p+104;p->list=list;if(!list)return 0;p->data=data;p->count=n;p->size=stride;p->flags=(s8*)(data+stride*n);return p;}
void handle_manager_free_unlocked(HM*p,s32 handle){s8*f=p->flags+(handle-(s32)p->data)/p->size;if(*f){*f=0;--p->used;}else cri_report_error(0,D_089546E8);}