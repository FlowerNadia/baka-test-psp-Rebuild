typedef struct Slot65 {void *vt;s8 used,kind;u8 pad6[2];void *id;s32 arg,n;u8 pad14[20];void (*cb)(void);struct Slot65 *self;} Slot65;
extern Slot65 D_08B211B0[64];extern u8 D_0895E4C0[],D_0894C6C0[];
void sjuni_default_error(void);void sj_lock(void);void sj_unlock(void);void sjuni_reset_unlocked(Slot65*);
static inline __attribute__((always_inline)) Slot65 *setup65(Slot65*base,s32 i,s32 kind,s32 arg,s32 n){volatile Slot65 *p;p=(Slot65*)(i*48+(u32)base);s32 ready=1;p->used=ready;((Slot65*)p)->kind=kind;p->vt=D_0895E4C0;p->id=D_0894C6C0;p->arg=arg;p->n=n/16;p->cb=sjuni_default_error;p->self=(Slot65*)p;sjuni_reset_unlocked((Slot65*)p);return (Slot65*)p;}
void *sjuni_create(s32 kind,s32 arg,s32 n){
s32 i,result;Slot65 *base;volatile Slot65 *p;s8 *q;
sj_lock();base=D_08B211B0;i=0;q=&base->used;
for(;i<64;){if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;if(!*q)break;q+=48;i++;}
result=0;if(i!=64){result=(s32)setup65(base,i,kind,arg,n);}
sj_unlock();return (void*)result;
}