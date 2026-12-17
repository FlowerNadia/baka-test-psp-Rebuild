typedef struct {u32 word0,word4;u64 pair8;u32 size,expanded,handle,id;u32 extra0,extra4;u64 extra8;u32 extra10,extra14,extra18,extra1C;s32 exists,crc;} FileInfo6;
typedef struct {u32 word0,word4;u64 pair8;u64 size,expanded;u32 handle,id,crc,extra0,extra4,unused;u64 extra8;} __attribute__((may_alias)) OutInfo6;
typedef struct {u8 pad[24];s32 mode;u8 pad2[12];u32 handle;} Context6;
extern char D_0895248C[];
extern void cri_binder_clear_file_info(FileInfo6*),cri_binder_join_paths(u32,u32,u32,u32),cri_copy_path_if_fits(u32,u32,u32),memset(void*,s32,s32),cri_binder_file_has_checked_source(FileInfo6*,s32*),cri_report_error(s32,char*),cri_binder_mark_aux_fallback(u32,s32);
extern s32 cri_binder_lookup_path_internal(Context6*,u32,s32,FileInfo6*,void*,s32*),cri_binder_get_kind_by_id(u32),cri_binder_get_cpk_crc_by_path(u32,u32,s32*),cpk_get_checksum_enabled(void),cri_binder_get_file_bind_type(FileInfo6*);
s32 cri_binder_resolve_loader_path(Context6 *ctx,u32 name,OutInfo6 *out,u32 replacement,u32 size,s32 *found){
FileInfo6 local;s32 status,r;local.crc=0;local.exists=0;
if(found)*found=0;
cri_binder_clear_file_info(&local);
status=cri_binder_lookup_path_internal(ctx,name,0,&local,&local.extra0,&local.exists);
if((local.exists!=1)&(replacement!=0)){
 if(ctx &&ctx->mode==2 &&ctx->handle)cri_binder_join_paths(replacement,size,ctx->handle,name);
 else cri_copy_path_if_fits(replacement,size,name);
 local.handle=replacement;
}
if((local.id==0)|(status!=0)){if(out)memset(out,0,64);return status;}
if(cri_binder_get_kind_by_id(local.id)==3){if(replacement){cri_binder_join_paths(replacement,size,local.handle,name);local.handle=replacement;}}
if(out){
u32 sz=local.size,exp=local.expanded;
out->word0=local.word0;out->extra8=0;out->pair8=local.pair8;out->handle=local.handle;out->id=local.id;out->size=sz;out->expanded=exp;out->crc=0;out->extra4=0;out->extra0=0;
}
if(found)*found=local.exists;
if((local.exists==0)|(out==0))return -1;
cri_binder_file_has_checked_source(&local,&local.exists);
if(!local.exists)return 0;
status=cri_binder_get_cpk_crc_by_path(local.extra14,name,&local.crc);out->crc=local.crc;
if(local.crc || out->size==0)goto copy;
if(cpk_get_checksum_enabled()==1){cri_report_error(1,D_0895248C);cri_binder_mark_aux_fallback(local.id,1);}
else {
copy:out->extra4=local.extra4;out->extra0=local.extra0;out->extra8=local.extra8;
}
if(cri_binder_get_file_bind_type(&local)==2){out->extra0=0;out->extra8=0;out->extra4=0;}
return status;
}