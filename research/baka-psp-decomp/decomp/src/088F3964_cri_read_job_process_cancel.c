typedef struct {s32 pad[3];u32 state;s32 count;s32 tail[13];s32 extra;} ResetState;
void cri_read_job_process_cancel(ResetState *p){switch(p->state){case 0:case 3:return;case 2:if(!p->count)p->state=3;return;case 6:p->extra=0;p->count=0;p->state=0;return;default:p->count=0;p->state=0;return;}}
