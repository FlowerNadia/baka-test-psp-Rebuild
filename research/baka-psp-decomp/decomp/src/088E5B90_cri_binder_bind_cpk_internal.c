typedef union {u32 v[8];struct {u32 w0,w4;u64 pair8;u32 size,expanded,handle,id;};} __attribute__((may_alias)) Header;
typedef struct {Header hdr; char pad[0x1b0]; u32 work,start,arg4,flags,end;} __attribute__((may_alias)) StreamWork;
typedef struct {char pad[0x14];s32 id;char pad2[0xc];s32 file;char pad3[0x14];StreamWork *work;} Handle;
extern void memset(u32,s32,u32);
extern s32 libc_cstring_length(u32);
extern s32 cri_binder_check_initialized(void);
extern void cri_binder_recycle_node(Handle*);
extern Handle *cri_binder_alloc_binding(s32,s32,u32,u32,s32,s32);
extern void cri_binder_calc_cpk_path_work_size(s32,s32,u32*);
extern void cri_binder_resolve_mount_path(s32,s32,void*,s32,u32,s32);
extern s32 cri_binder_get_kind_by_id(s32);
extern s32 cri_binder_resolve_loader_path(s32,s32,void*,s32,s32,s32*);
extern u32 cri_binder_alloc_work(u32);
extern void cri_binder_free_work(u32);
extern void cpk_mount_init(void*,u32,u32);
extern s32 cpk_mount_start(void*,u32,void*);
extern void cri_cs_enter(s32),cri_cs_leave(s32);
extern void cri_report_error(s32,void*),cri_report_error_code(s32,void*,s32);
extern char D_08951F4C[],D_08951F58[];
extern s32 cri_binder_critical_section,cri_binder_bind_unbind_lock;
static inline void parse_info(s32 *extra,s32 a,s32 file,void *info){cri_binder_resolve_loader_path(a,file,info,0,0,extra);}
s32 cri_binder_bind_cpk_internal(s32 arg0,s32 arg1,s32 arg2,u32 arg3,u32 arg4,s32 *arg5,s32 arg6){
Header out;struct {u32 w0,w4;u64 pair8;u64 size,expanded;u32 handle,id,crc,extra0,extra4,unused;u64 extra8;} info;s32 extra;u32 allocated=0;Handle *h;StreamWork*w;u32 p,end;u32 tmp2,tmp3;s32 mode;
if(arg5)*arg5=0;
if(cri_binder_check_initialized()!=0)return -1;
if((arg2==0)|(arg5==0)){cri_report_error_code(0,D_08951F4C,-2);return -2;}
if(arg3){if(arg4<0x328){cri_report_error(0,D_08951F58);return -2;}}
else {u32 *sizep=&arg4;cri_binder_calc_cpk_path_work_size(arg1,arg2,sizep);arg3=cri_binder_alloc_work(arg4);if(!arg3)return -1;allocated=arg3;}
memset(arg3,0,arg4);
cri_cs_enter(cri_binder_bind_unbind_lock);cri_cs_enter(cri_binder_critical_section);
h=cri_binder_alloc_binding(arg0,arg2,arg3,allocated,4,2);
cri_cs_leave(cri_binder_critical_section);cri_cs_leave(cri_binder_bind_unbind_lock);
if(h){
parse_info(&extra,arg1,h->file,&info);
out.id=info.id;out.size=(u32)info.size;out.expanded=(u32)info.expanded;
if(arg6&&info.extra0){out.w0=info.extra0;mode=1;out.handle=info.extra4;out.pair8=info.extra8;}
else{out.w0=info.w0;out.handle=info.handle;out.pair8=info.pair8;mode=0;}
p=(u32)h->work;p+=0x207;p=__builtin_allegrex_ins(p,0,0,5);
cri_binder_resolve_mount_path(arg1,arg2,&out,extra,p,0x100);
end=p+libc_cstring_length(p);end+=0x20;end=__builtin_allegrex_ins(end,0,0,5);
w=h->work;w->work=p;p=arg3+0x328;if(p<end)p=end;
w->hdr=out;w->end=0;w->flags=0;if(mode)w->flags=2;
if(cri_binder_get_kind_by_id(out.v[7])==3)w->hdr.v[7]=0;
w->start=p;*(volatile u32*)&w->arg4=arg4-(p-arg3);
cri_cs_enter(cri_binder_critical_section);cpk_mount_init((char*)w+0x20,w->start,w->arg4);cri_cs_leave(cri_binder_critical_section);
if(cpk_mount_start((char*)w+0x20,w->work,w))goto success8;
goto close8;
}
goto free8;
close8:cri_cs_enter(cri_binder_critical_section);cri_binder_recycle_node(h);cri_cs_leave(cri_binder_critical_section);
free8:if(__builtin_expect(allocated!=0,1))cri_binder_free_work(allocated);
return -1;
success8:*arg5=h->id;return 0;
}
