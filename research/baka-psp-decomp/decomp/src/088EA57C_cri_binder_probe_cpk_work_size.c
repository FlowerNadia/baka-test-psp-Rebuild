extern s32 D_08AE7054;extern char D_0895251C[],D_08952544[];
extern s32 cri_binder_get_cpk_header_work_size(void),libc_cstring_length(u32),cri_binder_get_kind_by_id(s32),cpk_mount_start(u32,u32,void*),cpk_mount_get_state(u32),cpk_mount_header_work_size(u32),cpk_mount_get_required_work_size(u32);
extern u32 cri_binder_alloc_work(s32);
extern void cri_binder_find_path(u32,u32,void*,s32*),cri_binder_resolve_mount_path(u32,u32,void*,s32,u32,s32),cpk_mount_init(u32,u32,s32),cpk_mount_set_header_only(u32,s32),cpk_bind_step(u32),cri_fs_service(void),cri_thread_delay_ms(s32),cpk_mount_destroy(u32),cri_binder_free_work(u32),cri_report_error(s32,char*),cri_report_error_code(s32,char*,s32);
s32 cri_binder_probe_cpk_work_size(u32 a,u32 b,u32 work,s32 size,s32 *out){
 struct {s32 hdr[8];s32 info;} local;s32 status,first,second;u32 owned=0,aligned,obj,buffer;
 local.info=0;
 if((b==0)|(out==0)){cri_report_error_code(0,D_08952544,-2);return -2;}
 *out=-1;
 if(size<cri_binder_get_cpk_header_work_size()+0x328){
 if(size<0x328)work=0;
 if(!D_08AE7054){cri_report_error(0,D_0895251C);return -2;}
 }
 if(__builtin_expect(!work,0)){work=cri_binder_alloc_work(0x328);size=0x328;if(!work)return -1;owned=work;}
 cri_binder_find_path(a,b,local.hdr,&local.info);
 aligned=work+31;aligned=__builtin_allegrex_ins(aligned,0,0,5);
 cri_binder_resolve_mount_path(a,b,local.hdr,local.info,aligned,256);
 obj=aligned+libc_cstring_length(aligned)+32;obj=__builtin_allegrex_ins(obj,0,0,5);
 buffer=obj+0x1c0;size-=buffer-work;
 if(cri_binder_get_kind_by_id(local.hdr[7])==3)local.hdr[7]=0;
 cpk_mount_init(obj,buffer,size);cpk_mount_set_header_only(obj,1);
 if(!cpk_mount_start(obj,aligned,local.hdr)){if(__builtin_expect(owned!=0,1))cri_binder_free_work(owned);return -1;}
 for(;;){cpk_bind_step(obj);status=cpk_mount_get_state(obj);if(status==18)break;if(status<0)break;cri_fs_service();cri_thread_delay_ms(1);}
 first=cpk_mount_header_work_size(*(u32*)(obj+0x190));second=cpk_mount_get_required_work_size(obj);
 if(second>first)first=second;first+=0x328;*out=first;
 cpk_mount_destroy(obj);if(__builtin_expect(owned!=0,1))cri_binder_free_work(owned);
 return status==18?0:-1;
}