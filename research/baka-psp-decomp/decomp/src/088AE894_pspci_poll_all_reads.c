typedef struct {s8 active,pad,state,mode;char p[16];s32 pos;char q[8];s32 amount,last;char z[88];} Slot;
extern Slot pspci_file_pool[40]; extern s32 D_08AE3248[2],pspci_read_outstanding;
extern s32 svm_try_set_flag(void*); extern s32 pspci_poll_async(Slot*); extern void svm_lock_type_2(void),svm_unlock_type_2(void);
static inline __attribute__((always_inline)) void update(Slot *p,s32 active){union{s32 word;s8 byte;}v;v.word=active;if(v.byte==1){switch(p->mode){case 0:break;case 2:if(pspci_poll_async(p)==0){s32 n,old;svm_lock_type_2();old=p->pos;n=p->amount;p->state=active;p->pos=old+n;p->last=n;p->mode=0;pspci_read_outstanding=0;svm_unlock_type_2();}break;case -1:p->state=3;break;}}}
void pspci_poll_all_reads(void){s32 i;Slot*p;if(svm_try_set_flag(D_08AE3248)){for(i=0;i<40;i+=2){p=&pspci_file_pool[i];union{s32 active;Slot*next;}reuse;reuse.active=p->active;update(p,reuse.active);reuse.next=p+1;update(reuse.next,reuse.next->active);}D_08AE3248[0]=0;}}
