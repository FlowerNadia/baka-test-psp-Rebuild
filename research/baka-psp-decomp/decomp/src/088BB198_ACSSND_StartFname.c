extern void acs_report_error(char*); extern void crw_strncpy_ignoring_capacity(s32,s32,s32,s32); extern void ACSSND_Start(void*,void*); extern char D_0894CE78[];
static inline void start(s32*p,s32*q,s32 v){q[0]=0;crw_strncpy_ignoring_capacity(p[13],256,v,256);ACSSND_Start(p,q);}
void ACSSND_StartFname(s32*p,s32 v){if(!p[22])acs_report_error(D_0894CE78);else start(p,p+12,v);}