extern s32 cri_ms_io_busy,cri_stdio_pool;
extern void handle_manager_get_stats(s32,s32,s32,s32);
s32 cri_ms_get_io_busy(void){return cri_ms_io_busy;}
s32 cri_stdio_get_pool_stats(s32 a,s32 b,s32 c){handle_manager_get_stats(cri_stdio_pool,a,b,c);return 0;}
extern u64 cpk_get_toc_size(void*,void*);
s32 cpk_has_ready_toc(s32*p){s32 r;if(*p!=18)r=0;else{u64 t=cpk_get_toc_size((char*)p+0x28,p);r=1;if(t==0)r=0;}return r;}
extern s32 cpk_lookup_member_id(s32,s32,s32,s32);
s32 cpk_lookup_id_info(s32 a,s32 b,u16 c){return cpk_lookup_member_id(a,b,0,c);}