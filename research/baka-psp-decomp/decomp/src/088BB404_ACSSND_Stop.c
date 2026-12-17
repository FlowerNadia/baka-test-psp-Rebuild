extern void acs_report_error(char *, ...);
extern void crw_strncpy_ignoring_capacity(s32);
extern void ACSSND_Start(void *,void *);
extern void acssnd_lock(void),acssnd_unlock(void),acssnd_begin_fade_out(void*,void*,s32,s32);
extern char D_0894CE78[],D_0894CF48[],D_0894CF78[],D_0894CFAC[];
void ACSSND_StartFname(void *a,void*b){s32*p=(s32*)((char*)a+0x30);if(!*(s32*)((char*)a+0x58)){acs_report_error(D_0894CE78,256,b,256);return;}*(s32*)((char*)a+0x30)=0;crw_strncpy_ignoring_capacity(*(s32*)((char*)a+0x34));ACSSND_Start(a,p);}
void ACSSND_StartMem(s32*p,s32 a,s32 b){s32*q=p+12;if(!p[22]){acs_report_error(D_0894CF48);return;}p[17]=b;p[12]=4;p[16]=a;ACSSND_Start(p,q);}
void ACSSND_StartMemIdx(s32*p,s32 a,s32 b){s32*q=p+12;if(!p[22]){acs_report_error(D_0894CF78);return;}p[19]=b;p[12]=5;p[18]=a;ACSSND_Start(p,q);}
typedef struct SoundVirtual SoundVirtual;typedef struct {s32(*pad[11])(SoundVirtual*);s32(*status)(SoundVirtual*);} SoundTable;struct SoundVirtual{SoundTable*vt;};
void ACSSND_Stop(s32*p){SoundVirtual*q;if(!p[22]){acs_report_error(D_0894CFAC);return;}q=*(SoundVirtual**)(p+2);if(q->vt->status(q)){acssnd_lock();acssnd_begin_fade_out(p,(char*)p+p[4]*12+24,0,2);acssnd_unlock();}}
