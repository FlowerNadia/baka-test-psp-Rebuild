extern volatile s32 sj_runtime_refcount;extern s32 D_08AE5ED8;
void sj_acquire_runtime_ref(void){sj_runtime_refcount++;if(sj_runtime_refcount!=1)return;D_08AE5ED8=0;}
extern void(*mfci_error_callback)(s32,char*,s32);extern s32 mfci_error_context;extern char D_0894F8F4[],D_0894F8D8[];
extern void svm_lock_type_1(void),svm_unlock_type_1(void);
static inline void report(char*m){if(mfci_error_callback)mfci_error_callback(mfci_error_context,m,0);}
typedef struct{s8 a,b,c,d;s32 unit,size,count,pos,bytes,units; s32 extra[7];} H;
void mfci_reset_read_state(H*p){if(!p){report(D_0894F8F4);return;}svm_lock_type_1();p->b=0;svm_unlock_type_1();}
s32 mfci_tell_blocks(H*p){if(!p){report(D_0894F8D8);return 0;}return p->pos;}
void mfci_close(H*p){s32 i;if(!p)return;svm_lock_type_1();p->b=0;svm_unlock_type_1();if(p->a==1){p->extra[6]=0;for(i=0;i<13;i++)((s32*)p)[i]=0;}}