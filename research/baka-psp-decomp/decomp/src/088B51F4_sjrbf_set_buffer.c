extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern char D_0894C4D4[],D_0894C534[];
static inline void report_error(const char*c,const char*m){char b[64];crw_strcpy_ignoring_capacity(b,64,c);crw_strcat_ignoring_capacity(b,64,m);sj_report_error(b);}
void sjrbf_set_buffer(s32*p,s32 b,s32 c,s32 d){sj_lock();if((p==0)|(b==0))report_error(D_0894C534,D_0894C4D4);else{p[7]=b;p[8]=c;p[9]=d;}sj_unlock();}
