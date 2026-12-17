extern void acs_report_error(char *, ...);
extern void crw_strncpy_ignoring_capacity(s32, s32, void *, s32);
typedef struct { char pad[0x30]; struct {s32 x; s32 handle;} req; char pad2[0x20]; s32 init; } Sound;
extern void ACSSND_Start(void *,void *);
extern void acssnd_lock(void),acssnd_unlock(void);
extern char D_0894CE78[],D_0894CFD8[],D_0894D004[],D_0894D038[];
void ACSSND_StartFname(Sound *a, void *b) {
void *p=&a->req;
if(!*(s32 *)((char *)a+0x58)) { acs_report_error(D_0894CE78); return; }
a->req.x=0; crw_strncpy_ignoring_capacity(*(s32 *)((char *)a+0x34),256,b,256); ACSSND_Start(a,p);
}
void ACSSND_Pause(void *a,s32 b) {
s32 i; char *p;
if(!*(s32 *)((char *)a+0x58)){acs_report_error(D_0894CFD8);return;}
acssnd_lock();
for(i=0,p=(char *)a+0x18;i<*(s32 *)((char *)a+0xA8);i++,p+=12) {
void *o=*(void **)p; ((void (*)(void *,s32))(*(void ***)o)[9])(o,b);
}
*(s32 *)((char *)a+0x68)=b;acssnd_unlock();
}
s32 ACSSND_GetStatPause(void *a) {
void *o;
if(!*(s32 *)((char *)a+0x58)){acs_report_error(D_0894D004);return 4;}
o=*(void **)((char *)a+8);return ((s32 (*)(void *))(*(void ***)o)[10])(o);
}
void *ACSSND_GetCprm(void *a) {
if(!*(s32 *)((char *)a+0x58)){acs_report_error(D_0894D038);return 0;}
return (char *)a+0x80;
}