/* identical to sjmem_get_id (matched), with its names changed by decompdecomp */
extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*);
extern char D_0894C4B4[],D_0894C4D4[],D_0894C558[],D_0894C564[];
static inline s32 error_text(char*code,char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);return 0;}
s32 sjrbf_get_id(void*p){s32 result;sj_lock();if(!p){result=error_text(D_0894C558,D_0894C4D4);}else if(!*((s32*)p+1)){result=0;error_text(D_0894C564,D_0894C4B4);}else result=*(s32*)((u8*)p+8);sj_unlock();return result;}