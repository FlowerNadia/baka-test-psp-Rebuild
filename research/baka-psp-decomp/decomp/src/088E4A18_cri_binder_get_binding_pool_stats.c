/* identical to cri_binder_get_handle_pool_stats (matched), with its names changed by decompdecomp */
extern s32 D_08AE6E1C,D_08AE6E24,cri_binder_binding_count,cri_binder_critical_section,cri_binder_id_capacity;
typedef struct Item Item; struct Item{s32 a;Item *next;s32 handle;char pad[12];s32 state;char pad2[4];s32 field20;char pad3[24];s32 field3c;};
extern Item *volatile D_08AE6E0C;
s32 cri_binder_check_initialized(void);void cri_cs_enter(s32);void cri_cs_leave(s32);void cri_binder_flush_release_queue(void);void cri_binder_recycle_tree(s32);void cri_binder_configure_allocator(s32,s32,s32);void cri_binder_reset_id_table(void);void cri_binder_destroy_mutexes(void);
s32 cri_binder_count_free_nodes_unlocked(void) __attribute__((noinline));
void cri_binder_get_binding_pool_stats(s32*a,s32*b,s32*c){if(a)*a=cri_binder_binding_count;if(b)*b=D_08AE6E24;if(c)*c=D_08AE6E1C;}
s32 cri_binder_count_free_nodes_unlocked(void){Item *p=D_08AE6E0C->next;s32 n=0;if(p)do{s32 v=p->state;p=p->next;n+=v==0;}while(p);return n;}
s32 cri_binder_count_free_nodes(void){s32 r=-1;if(cri_binder_check_initialized()==0){cri_cs_enter(cri_binder_critical_section);r=cri_binder_count_free_nodes_unlocked();cri_cs_leave(cri_binder_critical_section);}return r;}
void cri_binder_finalize(void){if(D_08AE6E0C){s32 h;cri_binder_flush_release_queue();h=D_08AE6E0C->handle;if(h)cri_binder_recycle_tree(h);cri_binder_configure_allocator(0,0,0);D_08AE6E0C->next=0;D_08AE6E0C->state=0;D_08AE6E0C->field20=0;D_08AE6E0C->field3c=0;cri_binder_id_capacity=0;D_08AE6E0C=0;cri_binder_reset_id_table();cri_binder_destroy_mutexes();}}