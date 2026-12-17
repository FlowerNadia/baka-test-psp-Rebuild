typedef struct {s32 state;u8 pad[32];s32 id;u8 tail[16];} Entry79;
typedef struct {s32 count;Entry79*entries;} List79;
typedef struct{u8 pad[60];List79*list;} Owner79;
typedef struct{u8 pad[24];s32 active;} Info79;
Info79*cri_binder_lookup_bind_id(s32);
s32 cri_binder_invalidate_detached_file_entries(Owner79*owner){s32 result=0;List79*l=owner->list;s32 n=l->count;Entry79*p=l->entries;s32 i;for(i=0;i<n;i++,p++){Info79*info=cri_binder_lookup_bind_id(p->id);if(p->state!=6){if(info){if(__builtin_expect(info->active==0,0)){p->state=6;result++;}}}}return result;}