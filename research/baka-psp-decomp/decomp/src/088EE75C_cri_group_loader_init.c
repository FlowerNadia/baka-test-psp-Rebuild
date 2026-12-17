typedef struct {s32 a,b,c,d,e;} Group;
extern s32 cri_group_loader_initialized; extern Group *cri_group_loader_pools; extern Group cri_group_loader_pool_storage;
extern char D_08952D40[],D_08952D8C[],D_08952DC8[];
void cri_group_loader_destroy_pools(Group*);void cri_report_error(s32,char*);s32 handle_manager_work_size(s32,s32);s32 handle_manager_create(s32,s32,s32,s32);
s32 cri_group_loader_init(s32 a,s32 b,s32 p,s32 size){
s32 x,y; Group *g=&cri_group_loader_pool_storage;
if(cri_group_loader_initialized){cri_report_error(0,D_08952DC8);return -1;}
cri_group_loader_initialized=1;
if(a==0) return 0;
if(cri_group_loader_pools) return -1;
if(a<1||b<1){cri_report_error(0,D_08952D40);return -1;}
x=handle_manager_work_size(696,a);y=handle_manager_work_size(16,b);
if(size<x+y){cri_report_error(0,D_08952D8C);return -1;}
if(a>0){g->c=handle_manager_create(696,a,p,x);p+=x;cri_group_loader_pool_storage.a=a;}
if(b>0){g->d=handle_manager_create(16,b,p,y);g->b=b;}
if(g->c==0||g->d==0){cri_group_loader_destroy_pools(g);return -1;}
cri_group_loader_pools=g;
return 0;
}