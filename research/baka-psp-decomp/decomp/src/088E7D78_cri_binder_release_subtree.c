extern void cri_binder_run_queued_cleanup(void),cri_binder_release_queued_node(s32),cri_binder_release_queued_by_tag(s32),cri_binder_set_queued_tags(s32),cri_cs_enter(s32),cri_cs_leave(s32);
extern s32 cri_binder_count_free_nodes_unlocked(void),cri_binder_stage_unbind(s32,s32);
extern s32 cri_binder_critical_section,cri_binder_release_queue_lock;
s32 cri_binder_release_subtree(s32 a,s32 b){
 s32 start,elapsed;
 cri_cs_enter(cri_binder_release_queue_lock);cri_cs_enter(cri_binder_critical_section);
 start=cri_binder_count_free_nodes_unlocked();
 if(cri_binder_stage_unbind(a,b)){
 cri_cs_leave(cri_binder_critical_section);cri_binder_run_queued_cleanup();cri_cs_enter(cri_binder_critical_section);
 cri_binder_release_queued_node(a);cri_binder_release_queued_by_tag(b);cri_binder_set_queued_tags(0);
 }
 elapsed=cri_binder_count_free_nodes_unlocked()-start;
 cri_cs_leave(cri_binder_critical_section);cri_cs_leave(cri_binder_release_queue_lock);return elapsed;
}