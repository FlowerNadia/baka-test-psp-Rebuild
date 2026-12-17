extern void acssnd_reset_fields(void *);
extern void acs_report_error(char *, ...);
extern void crw_strncpy_ignoring_capacity(s32);
extern void ACSSND_Start(void *,void *);
extern char D_0894CE78[], D_0894CE10[], D_0894CE44[];

void acssnd_reset_if_present(void *a) { if(a) acssnd_reset_fields(a); }
s32 acssnd_is_initialized(void *a) { return *(s32 *)((char *)a+0x58); }
void ACSSND_StartFname(void *a, void *b) {
s32 *p=(s32 *)((char *)a+0x30);
if(!*(s32 *)((char *)a+0x58)) { acs_report_error(D_0894CE78,0x100,b,0x100); return; }
*(s32 *)((char *)a+0x30)=0; crw_strncpy_ignoring_capacity(*(s32 *)((char *)a+0x34)); ACSSND_Start(a,p);
}
void *ACSSND_Create(void *a,u32 size) {
if(!a) { acs_report_error(D_0894CE44); return 0; }
if(size<0xE4) { acs_report_error(D_0894CE10); return 0; }
acssnd_reset_fields(a); return a;
}