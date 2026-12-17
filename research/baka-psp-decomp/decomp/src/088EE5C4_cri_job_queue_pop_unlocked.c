extern s32 cri_job_list_pop_highest_priority(s32);
s32 cri_job_queue_pop_unlocked(s32 *a){s32 r; if(a[22]) {r=a[22]; a[22]=0;} else {r=cri_job_list_pop_highest_priority(a[21]);} return r;}