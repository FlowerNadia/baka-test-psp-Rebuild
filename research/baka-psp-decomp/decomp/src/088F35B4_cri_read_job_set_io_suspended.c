extern s32 cri_read_job_io_suspended;
void cri_read_job_set_io_suspended(s32 a){cri_read_job_io_suspended=a;}
void cpk_toc_init(s32*p){p[1]=0;p[0]=0;}
void cpk_itoc_clear_offset_cache(s32*p){p[8]=0;p[6]=0;p[7]=0;}
s32 cpk_itoc_estimate_cache_entries(s32*p,s32 n){return (p[3]+p[2])/n+1;}