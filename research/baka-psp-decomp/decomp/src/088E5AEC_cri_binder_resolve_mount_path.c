extern void cri_binder_join_paths(s32,s32,s32,s32);
extern void cri_binder_build_source_path(s32,s32,s32,s32);
void cri_binder_resolve_mount_path(void *a,s32 b,s32 c,s32 d,s32 e,s32 f){
s32 v;if((d!=1)&(a!=NULL)){if(*(s32*)((u8*)a+24)==2){v=*(s32*)((u8*)a+40);if(v){cri_binder_join_paths(e,f,v,b);return;}}}cri_binder_build_source_path(c,b,e,f);
}