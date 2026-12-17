/* identical to cpk_has_default_allocator (matched), with its names changed by decompdecomp */
extern s32 D_08AE7A14, cpk_default_allocator_storage;
extern void cpk_configure_allocator(s32*,s32*,s32,s32,s32);
extern s32 cpk_get_checksum_enabled(void);
extern s32 cri_loader_create_secondary_wrapper(s32*);
extern void cri_loader_set_auto_close(s32,s32),cri_loader_cancel(s32),cri_loader_destroy(s32);
typedef struct {u8 pad[0x198];s32 handle,b,c,pad2;s64 value;} EDObj;
s32 cri_service_is_initialized(void){return D_08AE7A14!=0;}
void cpk_set_default_allocator(s32 a,s32 b,s32 c){cpk_configure_allocator(&D_08AE7A14,&cpk_default_allocator_storage,a,b,c);}
void cpk_mount_init_checksum_loader(EDObj*p,s32 a,s32 b,s32 unused,s64 val){
if(cpk_get_checksum_enabled()!=1){p->value=0;p->handle=0;p->b=0;p->c=0;}
else if(cri_loader_create_secondary_wrapper(&p->handle)!=0){p->handle=0;}
else {cri_loader_set_auto_close(p->handle,0);p->value=val;p->b=b;p->c=a;}}
void cpk_mount_release_checksum_loader(EDObj*p){s32 h=p->handle;if(h){cri_loader_set_auto_close(h,0);cri_loader_cancel(p->handle);cri_loader_destroy(p->handle);}p->handle=0;p->value=0;p->b=0;p->c=0;}