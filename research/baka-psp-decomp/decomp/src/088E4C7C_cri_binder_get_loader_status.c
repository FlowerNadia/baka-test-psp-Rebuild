extern s32 cri_loader_get_status(s32,void*); extern void cri_loader_service(void),cri_thread_delay_ms(s32);
s32 cri_binder_get_loader_status(s32 a){s32 v[4];return cri_loader_get_status(a,v)==0?v[0]:3;}
s32 cri_binder_wait_for_loader(s32 a){s32 t,r;loop:t=cri_binder_get_loader_status(a);r=0;if(t!=2){r=-1;if(t!=3){cri_loader_service();cri_thread_delay_ms(1);goto loop;}}return r;}
extern void *cri_binder_lookup_bind_id(s32);extern void cri_loader_set_auto_close(s32,s32);
extern void cri_loader_load_with_handle(s32,s32,s32,s32,s64,s32,s64);
s32 cri_binder_begin_handle_close(s32 a,s32 b,s32*p){s32 t,r=0;if(!((p[0]==0)|(b==0))&&(!(t=p[7])||(r=0,(u32)(*(s32*)((u8*)cri_binder_lookup_bind_id(t)+0x18)-4)>=2))){cri_loader_set_auto_close(a,1);cri_loader_load_with_handle(a,p[0],b,0,0,0,0);r=1;}return r;}
extern s32 cri_binder_check_initialized(void),criBinderAllocHandle(void);
extern void cri_cs_enter(s32),cri_cs_leave(s32),cri_report_error_code(s32,char*,s32);
extern char D_08951D80[];extern s32 cri_binder_critical_section,cri_binder_bind_unbind_lock;
s32 cri_binder_create(s32*p){s32 t,r;if(p)*p=0;r=-1;if(!cri_binder_check_initialized()){if(p){cri_cs_enter(cri_binder_bind_unbind_lock);cri_cs_enter(cri_binder_critical_section);t=criBinderAllocHandle();cri_cs_leave(cri_binder_critical_section);cri_cs_leave(cri_binder_bind_unbind_lock);*p=t;r=t?0:-1;}else{cri_report_error_code(0,D_08951D80,-2);r=-2;}}return r;}