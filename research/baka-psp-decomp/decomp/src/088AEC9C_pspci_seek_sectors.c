typedef struct {s8 b0,b1,b2,b3;s32 x4;s64 size;s32 count;s32 pos;volatile s32 pos2;char *buf;s32 amount,last;} File;
extern void (*pspci_error_callback)(s32,char*,s32);extern s32 pspci_error_context,pspci_read_outstanding;extern char D_0894BD60[],D_0894BD90[],pspci_device_prefix[];
extern s32 pspci_poll_async(void),svm_lock_type_2(void),svm_unlock_type_2(void);
extern s32 libc_cstring_length(const char*);extern void *libc_copy_bytes(void*,const void*,u32);
s32 pspci_seek_sectors(File*p,s32 n,s32 mode){s32 a,b;if(!p){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BD60,0);return 0;}if(mode==0)p->pos=n;else if(mode==2)p->pos=p->count+n;else if(mode==1)p->pos+=n;a=p->count;b=*(volatile s32*)&p->pos;p->last=0;b=__builtin_allegrex_min(a,b);b=b>0?b:0;*(volatile s32*)&p->pos=b;p->pos2=b;return b;}
void pspci_poll_read(File*p){switch(p->b3){case 0:break;case 2:if(!pspci_poll_async()){svm_lock_type_2();p->b2=1;p->pos+=p->amount;p->last=p->amount;p->b3=0;pspci_read_outstanding=0;svm_unlock_type_2();}break;case -1:p->b2=3;break;}}
void pspci_report_error(s32 n,char*msg){if(pspci_error_callback)pspci_error_callback(pspci_error_context,msg,n);}
extern s32 pspci_preopen_table[];extern void pspci_find_preopen_entry(s32*,s32,s32,s32);
void pspci_reset_preopen_table(void){pspci_preopen_table[0]=0;pspci_preopen_table[3]=0;pspci_preopen_table[1]=0;pspci_preopen_table[2]=0;}
void pspci_lookup_preopened(s32 a,s32*p){s32 n=pspci_preopen_table[0];p[0]=0;p[1]=0;if(n)pspci_find_preopen_entry(p,a,n,pspci_preopen_table[1]);}
