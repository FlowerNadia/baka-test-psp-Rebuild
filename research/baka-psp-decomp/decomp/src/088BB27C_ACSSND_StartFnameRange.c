extern void acs_report_error(char *);
extern void crw_strncpy_ignoring_capacity(s32,s32,s32,s32);
extern void ACSSND_Start(void *,void *);
extern char D_0894CEE0[];
static inline void start(s32 *p,s32 *q,s32 v,s32 a,s32 b){q[0]=2;crw_strncpy_ignoring_capacity(p[13],256,v,256);p[20]=a;p[21]=b;ACSSND_Start(p,q);}
void ACSSND_StartFnameRange(s32 *p,s32 v,s32 a,s32 b){if(!p[22])acs_report_error(D_0894CEE0);else start(p,p+12,v,a,b);}