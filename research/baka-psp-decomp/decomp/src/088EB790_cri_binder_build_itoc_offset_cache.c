typedef struct {u8 pad[60];u8 *work;} WorkObj;
extern s32 cri_binder_get_itoc_cache_work_size(s32,s32,s32*),cpk_has_ready_itoc(void*),cpk_mount_build_itoc_offset_cache(void*,void*,u32,s32);
extern WorkObj *cri_binder_lookup_bind_id(s32);
extern void cri_report_error(s32,char*);
extern char D_089526F8[];
s32 cri_binder_build_itoc_offset_cache(s32 a,s32 b,void *mem,s32 size){s32 need[4];s32 r=cri_binder_get_itoc_cache_work_size(a,b,need);if(r)return r;if(size<need[0]){cri_report_error(0,D_089526F8);return -1;}else{u8 *w=cri_binder_lookup_bind_id(a)->work+32;s32 state=cpk_has_ready_itoc(w);if(state==1){u32 al=(u32)mem+31; u32 n=(u32)size>>3; al&=~31U; if(cpk_mount_build_itoc_offset_cache(w,(void*)al,n,b)!=0)return 0;else return -1;}return 0;}}