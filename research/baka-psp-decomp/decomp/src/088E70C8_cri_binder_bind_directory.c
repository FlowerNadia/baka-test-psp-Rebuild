typedef struct Obj70 { s32 pad0[5]; s32 id; s32 pad18[2]; s32 state; s32 data; s32 pad28[5]; struct Obj70 *child; } Obj70;
extern void memset(s32,s32,s32);extern s32 cri_binder_check_initialized(void);extern void cri_binder_clear_file_info(Obj70*);extern void cri_binder_ensure_trailing_separator(s32,s32,s32,s32);extern Obj70 *cri_binder_alloc_binding(s32,s32,s32,s32,s32,s32);extern void cri_binder_calc_directory_work_size(s32,s32,s32*);extern s32 cri_binder_alloc_work(s32);extern void cri_binder_free_work(s32);extern void cri_cs_enter(s32);extern void cri_cs_leave(s32);extern void cri_report_error_code(s32,char*,s32);extern char D_08952188[],D_08952194[];extern s32 cri_binder_node_path_capacity,cri_binder_critical_section,cri_binder_bind_unbind_lock;
s32 cri_binder_bind_directory(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 *arg5) {
 s32 owned=0; Obj70 *obj; s32 *child;
 if(arg5) *arg5=0;
 if(cri_binder_check_initialized()!=0) return -1;
 if((arg2==0)|(arg5==0)) {cri_report_error_code(0,D_08952188,-2); return -2;}
 if(arg3) {if(arg4<0x48) {cri_report_error_code(0,D_08952194,-2);return -2;}}
 else {cri_binder_calc_directory_work_size(arg1,arg2,&arg4);arg3=cri_binder_alloc_work(arg4);if(!arg3) return -1;owned=arg3;}
 memset(arg3,0,arg4);
 cri_cs_enter(cri_binder_bind_unbind_lock);cri_cs_enter(cri_binder_critical_section);
 obj=cri_binder_alloc_binding(arg0,arg2,arg3,owned,3,1);
 cri_cs_leave(cri_binder_critical_section);cri_cs_leave(cri_binder_bind_unbind_lock);
 if(!obj) { if(!owned) goto failure; cri_binder_free_work(owned); failure: return -1; }
 cri_binder_ensure_trailing_separator(obj->data,cri_binder_node_path_capacity,0x5C,0x2F);
 child=(s32*)obj->child;cri_binder_clear_file_info((Obj70*)child);
 { s32 data=obj->data; child[8]=arg1; child[6]=data; }obj->state=2;*arg5=obj->id;
 return 0;
}