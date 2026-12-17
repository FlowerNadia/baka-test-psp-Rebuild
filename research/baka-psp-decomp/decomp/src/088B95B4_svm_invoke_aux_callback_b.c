typedef struct{void(*fn)(s32);s32 arg;} Callback;
extern Callback D_08AE5A6C;
void svm_invoke_aux_callback_b(void){if(D_08AE5A6C.fn)D_08AE5A6C.fn(D_08AE5A6C.arg);}
typedef struct Voice Voice;typedef struct{char pad[0x24];void(*stop)(Voice*,s32);char pad28[0x1c];void*(*get)(Voice*);} VTable;
struct Voice{VTable *vt;};
extern void acs_report_error(char*,...);
extern char D_0894CD30[],D_0894CD60[];
typedef struct{Voice *voices[0x16];s32 init;char pad5c[0x40];s32 kind;char pada0[8];s32 count;} Sound;
void *ACSSND_GetAdxt(Sound*p,s32 i){void*r=0;if(!p->init)acs_report_error(D_0894CD30);else if(p->kind!=1 && i>=0 && i<p->count){Voice*v=p->voices[i];r=v->vt->get(v);}return r;}
void *ACSSND_GetAixp(Sound*p,s32 i){void*r=0;if(!p->init)acs_report_error(D_0894CD60);else if(p->kind!=0 && i>=0 && i<p->count){Voice*v=p->voices[i];r=v->vt->get(v);}return r;}
extern void acssnd_lock(void),acssnd_unlock(void);
#define F(p,o) (*(s32*)((char*)(p)+(o)))
void acssnd_advance_voice(void*p){s32 n;acssnd_lock();if(!F(p,0x68)&&F(p,0x6c)==1){Voice*v=*(Voice**)((char*)p+8);v->vt->stop(v,0);}n=F(p,0x10);F(p,0x10)=n+1;F(p,0x14)=n;if(F(p,0x10)>=F(p,0xa8))F(p,0x10)=0;F(p,0xc)=F(p,0x18+F(p,0x14)*12);F(p,8)=F(p,0x18+F(p,0x10)*12);acssnd_unlock();}