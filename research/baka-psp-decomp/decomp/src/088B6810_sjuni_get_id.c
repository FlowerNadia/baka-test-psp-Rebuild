extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*);
extern char D_0894C6F4[],D_0894C714[],D_0894C730[],D_0894C73C[];
static inline s32 error_text(char*code,char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);return 0;}
s32 sjuni_get_id(void*p){s32 result;sj_lock();if(!p){result=error_text(D_0894C730,D_0894C714);}else if(!*((s8*)p+4)){result=0;error_text(D_0894C73C,D_0894C6F4);}else result=*(s32*)((u8*)p+8);sj_unlock();return result;}