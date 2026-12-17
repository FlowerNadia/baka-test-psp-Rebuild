typedef struct Bind { u8 pad0[12]; void (*callback)(void); u8 pad10[8]; s32 x18,x1c,x20,x24; u8 pad28[16]; s32 x38,x3c; } Bind;
extern Bind *D_08AE6E0C;
extern s32 cri_binder_node_path_capacity,D_08AE6E1C,D_08AE6E24,cri_binder_binding_count;
extern char D_08951E90[],D_08951EE8[];
extern Bind *cri_binder_allocate_child(Bind *);
extern s32 libc_cstring_length(s32);
extern void cri_binder_copy_normalized_path(s32,s32,s32,s32);
extern void cri_report_error(void *,char *,...);
extern void cri_binder_cleanup_binding(void);
static inline s32 align_size(s32 x){return (x+31)&~31;}
Bind *cri_binder_alloc_binding(Bind *arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 arg5){
 Bind *p;
 if(!arg0) arg0=D_08AE6E0C;
 if(!arg0->x18) return NULL;
 if(cri_binder_binding_count >= D_08AE6E1C){cri_report_error(0,D_08951E90);return NULL;}
 p=cri_binder_allocate_child(arg0);
 if(!p){cri_report_error(0,D_08951EE8);return NULL;}
 cri_binder_binding_count++;
 if(D_08AE6E24 < cri_binder_binding_count) D_08AE6E24 = cri_binder_binding_count;
 if(__builtin_expect(arg1!=0,1)) cri_binder_copy_normalized_path(p->x24,cri_binder_node_path_capacity,arg1,libc_cstring_length(arg1));
 p->callback=cri_binder_cleanup_binding;
 p->x18=arg4;p->x1c=arg5;p->x20=1;p->x38=arg3;
 p->x3c=align_size(arg2);
 return p;
}