extern s32 cri_binder_check_initialized(void),func_088E4A50(void);
extern void cri_cs_enter(s32),cri_cs_leave(s32),cri_report_error_code(s32,char*,s32);
extern char D_08951D80[];extern s32 cri_binder_critical_section,cri_binder_bind_unbind_lock;
s32 cri_binder_create(s32*p){s32 t;if(p)*p=0;if(cri_binder_check_initialized())return -1;if(!p){cri_report_error_code(0,D_08951D80,-2);return -2;}
cri_cs_enter(cri_binder_bind_unbind_lock);cri_cs_enter(cri_binder_critical_section);t=func_088E4A50();cri_cs_leave(cri_binder_critical_section);cri_cs_leave(cri_binder_bind_unbind_lock);*p=t;if(t==0)return -1;return 0;}
