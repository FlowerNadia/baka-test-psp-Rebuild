extern s32 adxt_init_refcount;extern void ADXT_Finish(void),adxt_init(void);
void adxt_reinitialize(void){while(adxt_init_refcount>0)ADXT_Finish();adxt_init();}
extern void crifs_format_id_path(char*,u16,char*,s32),adxt_start_file(void*,char*);
void adx_start_range_by_id(void*p,char*a,u16 id){char buf[256];crifs_format_id_path(a,id,buf,256);adxt_start_file(p,buf);}