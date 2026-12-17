extern s32 *cri_group_loader_pools;extern char D_08952E40[];
extern void cri_report_error(s32,char*);extern void handle_manager_get_stats(s32,s32,s32,s32);
s32 cri_group_loader_get_pool_stats(s32 a,s32 b,s32 c){if(!cri_group_loader_pools){cri_report_error(0,D_08952E40);return -1;}handle_manager_get_stats(cri_group_loader_pools[2],a,b,c);return 0;}