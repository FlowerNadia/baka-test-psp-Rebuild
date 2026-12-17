typedef struct{void(*fn)(s32);s32 arg;} Callback;
extern Callback D_08AE5A6C;
void svm_invoke_aux_callback_b(void){if(D_08AE5A6C.fn)D_08AE5A6C.fn(D_08AE5A6C.arg);}
typedef struct Voice Voice;typedef struct{char pad[0x24];void(*stop)(Voice*,s32);char pad28[0x1c];void*(*get)(Voice*);} VTable;
struct Voice{VTable *vt;};
extern void acs_report_error(char*,...);
extern char D_0894CD30[],D_0894CD60[];
typedef struct{Voice *voices[0x16];s32 init;char pad5c[0x40];s32 kind;char pada0[8];s32 count;} Sound;
void *ACSSND_GetAdxt(Sound*p,s32 i){void*r;if(!p->init){acs_report_error(D_0894CD30);r=0;}else{r=0;if(p->kind!=1){if(i>=0){if(i<p->count){Voice*v=p->voices[i];r=v->vt->get(v);}}}}return r;}
void *ACSSND_GetAixp(Sound*p,s32 i){void*r;if(!p->init){acs_report_error(D_0894CD60);r=0;}else{r=0;if(p->kind!=0){if(i>=0){if(i<p->count){Voice*v=p->voices[i];r=v->vt->get(v);}}}}return r;}
extern void acssnd_lock(void),acssnd_unlock(void);
#define F(p,o) (*(s32*)((char*)(p)+(o)))
typedef struct {s32 cur,prev,index,old;struct {s32 value,pad[2];} rec[1];} Ring;
void acssnd_advance_voice(void*p){s32 n;Ring*q;acssnd_lock();if(!F(p,0x68)&&F(p,0x6c)==1){Voice*v=*(Voice**)((char*)p+8);v->vt->stop(v,0);}n=F(p,0x10);q=(Ring*)((char*)p+8);F(p,0x14)=n;F(p,0x10)=n+1;if(F(p,0x10)>=F(p,0xa8))F(p,0x10)=0;F(p,0xc)=q->rec[F(p,0x14)].value;F(p,8)=q->rec[F(p,0x10)].value;acssnd_unlock();}