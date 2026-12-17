extern s32 cri_ms_suspend_requested;
s32 cri_ms_get_suspend_request(void){return cri_ms_suspend_requested;}
void cri_job_list_clear(s32 *p){p[1]=0;p[0]=0;}
void cri_read_job_set_event_callback(s32 *p,s32 a,s32 b){p[24]=b;p[23]=a;}
extern void cpk_lookup_member_id(void *,s32,void *,u32);
void cpk_lookup_id_extent(void *p,void *q,u32 n){cpk_lookup_member_id(p,0,q,n&0xFFFF);}