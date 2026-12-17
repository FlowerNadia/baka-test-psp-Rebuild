typedef struct {s8 b0,b1,b2,b3;s32 x4;s64 size;s32 count,pos,pos2;char *buf;s32 amount,last;} File;
extern void (*pspci_error_callback)(s32,char*,s32);extern s32 pspci_error_context,pspci_read_outstanding;extern char D_0894BD60[];
extern s32 pspci_poll_async(void),svm_lock_type_2(void),svm_unlock_type_2(void);
extern void *memset(void*,s32,u32);
extern s64 sceIoLseek(s32,s64,s32);
s32 pspci_seek_sectors(volatile File*p,s32 n,s32 mode){s32 a,b;if(!p){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BD60,0);return 0;}switch(mode){case 0:p->pos=n;break;case 2:p->pos=p->count+n;break;case 1:p->pos+=n;break;}a=p->count;b=p->pos;p->last=0;b=a<b?a:b;b=b>0?b:0;p->pos=b;p->pos2=b;return b;}
void pspci_poll_read(File*p){switch(p->b3){case 0:break;case 2:if(!pspci_poll_async()){svm_lock_type_2();p->b2=1;p->pos+=p->amount;p->last=p->amount;p->b3=0;pspci_read_outstanding=0;svm_unlock_type_2();}break;case -1:p->b2=3;break;}}
void pspci_pad_final_sector(File*p){s64 end=((s64)p->pos+(s64)p->amount)<<11;if(p->size<end){u32 excess=(u32)end-(u32)p->size;memset(p->buf+(p->amount<<11)-excess,0,excess);}}
s32 pspci_measure_and_rewind(s32 fd){s64 end=sceIoLseek(fd,0,2);s32 r=0;if((s32)end>=0){sceIoLseek(fd,0,0);r=(s32)end;}return r;}