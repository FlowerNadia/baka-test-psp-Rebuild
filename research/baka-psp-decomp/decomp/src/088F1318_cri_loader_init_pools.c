typedef struct {s32 a,b,c;} Info;
extern void memset(void*,s32,s32),cri_report_error_code(s32,char*,s32);
extern s32 cri_loader_calculate_work_size(Info,s32*),handle_manager_work_size(s32,s32),handle_manager_create(s32,s32,u8*,s32);
extern char D_08953610[],D_0895361C[];extern s32 cri_loader_primary_pool,cri_loader_secondary_pool,cri_loader_path_capacity;
static inline s32 query(Info *p,s32 *n){return cri_loader_calculate_work_size(*p,n);}
s32 cri_loader_init_pools(Info info,u8 *buf,s32 len){
s32 count; s32 size;u8 *p; s32 rest;
if(len<0){cri_report_error_code(0,D_0895361C,-2);return -2;}
if(query(&info,&count)!=0||len<count){cri_report_error_code(0,D_08953610,-3);return -3;}
if(len==0)return 0;
memset(buf,0,len);
p=buf;{s32 x=info.c+7;x+=((u32)(x>>31)>>29);x=__builtin_allegrex_ins(x,0,0,3);size=x+0x128;}
rest=len;
if(info.a>0){
count=handle_manager_work_size(size,info.a);
cri_loader_primary_pool=handle_manager_create(size,info.a,p,rest);
if(!cri_loader_primary_pool)return -1;
p+=count;rest-=count;
}
if(info.b>0){
*(volatile s32*)&count=handle_manager_work_size(size,info.b);
cri_loader_secondary_pool=handle_manager_create(size,info.b,p,rest);
if(!cri_loader_secondary_pool)return -1;
}
cri_loader_path_capacity=info.c;return 0;
}