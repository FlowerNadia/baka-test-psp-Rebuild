typedef struct RcvObj {s32 active,stat;void *in,*out;s32 rest[11];s32 a,b;} RcvObj;
extern char D_0894F4C8[],D_0894F4F0[],D_0894F518[],D_0894F554[],rcv_version_string[],rcv_converter_pool[];
extern s32 rcv_init_refcount; extern char *D_08AE5DC0;
extern void rcv_report_error(char*);
extern void rcv_init_error_state(void);
extern void *memset(void*,s32,s32);
extern void rcv_apply_config_defaults(RcvObj*);
extern void rcv_select_conversion(RcvObj*);
s32 rcv_get_state(RcvObj *p){if(!p){rcv_report_error(D_0894F4C8);return 0;}return p->stat;}
void rcv_init(void){if(!rcv_init_refcount){D_08AE5DC0=rcv_version_string;rcv_init_error_state();memset(rcv_converter_pool,0,0x880);}rcv_init_refcount++;}
void rcv_destroy(RcvObj*p){if(!p){rcv_report_error(D_0894F4F0);return;}if(p->active==1){p->stat=0;*(s32*)((char*)p+0x3c)=0;*(s32*)((char*)p+0x40)=0;}memset(p,0,0x44);p->active=0;}
void rcv_start(RcvObj*p){if(!p){rcv_report_error(D_0894F554);return;}if(!p->in||!p->out){rcv_report_error(D_0894F518);return;}rcv_apply_config_defaults(p);rcv_select_conversion(p);p->stat=1;}