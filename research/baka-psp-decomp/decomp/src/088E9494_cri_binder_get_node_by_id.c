typedef struct Binder {u32 head;u32 pad[3];u32 value;u32 pad14; s32 kind;u32 pad1c[8];u32 data;} Binder;
extern char cri_binder_err_non_cpk_mount_request[],D_089522A8[],cri_binder_err_get_priority_argument[],cri_binder_err_set_priority_bind_id[],cri_binder_err_priority_missing_link[];
extern s32 cri_binder_critical_section;
extern Binder *cri_binder_lookup_bind_id(s32);
extern void cri_report_error_code(s32,const char*,s32);
extern void cri_report_error(s32,const char*,u32);
extern void cri_cs_enter(s32),cri_cs_leave(s32),cri_binder_reorder_by_priority(Binder*);
void *cri_binder_get_cpk_mount(Binder*a){void *result;if(a->kind==4)result=(char*)a->data+32;else {cri_report_error(0,cri_binder_err_non_cpk_mount_request,(u32)a);result=0;}return result;}
s32 cri_binder_get_node_by_id(s32 a,Binder**out){if(out)*out=0;a=(s32)cri_binder_lookup_bind_id(a);if(a){if(out)*out=(Binder*)a;a=0;}else {cri_report_error_code(0,D_089522A8,-2);a=-2;}return a;}
s32 cri_binder_get_priority(s32 a,u32*out){Binder*p=cri_binder_lookup_bind_id(a);if((p==0)|(out==0)){cri_report_error_code(0,cri_binder_err_get_priority_argument,-2);return -2;}cri_cs_enter(cri_binder_critical_section);*out=p->value;cri_cs_leave(cri_binder_critical_section);return 0;}
s32 cri_binder_set_priority(s32 a,u32 value){Binder*p=cri_binder_lookup_bind_id(a);if(!p){cri_report_error_code(0,cri_binder_err_set_priority_bind_id,-2);return -2;}if(!p->head){cri_report_error(0,cri_binder_err_priority_missing_link,-2);return -1;}cri_cs_enter(cri_binder_critical_section);p->value=value;cri_binder_reorder_by_priority(p);cri_cs_leave(cri_binder_critical_section);return 0;}