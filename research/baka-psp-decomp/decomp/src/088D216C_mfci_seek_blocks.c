typedef struct {s32 pad[3];s32 count;s32 pos;} Obj;
extern void svm_lock_type_1(void),svm_unlock_type_1(void);
extern void (*mfci_error_callback)(s32,const char*,s32);
extern s32 mfci_error_context;
extern char D_0894F85C[];
s32 mfci_seek_blocks(Obj*p,s32 n,s32 mode) {
s32 a,b;
if(!p){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F85C,0);return 0;}
svm_lock_type_1();
if(mode==0)p->pos=n;
else if(mode==2)p->pos=p->count+n;
else if(mode==1)p->pos+=n;
a=p->count;b=*(volatile s32*)&p->pos;b=__builtin_allegrex_min(a,b);b=__builtin_allegrex_max(b,0);*(volatile s32*)&p->pos=b;
svm_unlock_type_1();
return p->pos;
}