extern s32 cri_io_resolve_device(s32,s32*,s32*),cri_loader_create_secondary_wrapper(s32*);
extern void cri_loader_set_auto_close(s32,s32);
extern void cri_loader_load_path(s32,s32,s32,s64,s64,s32,s64);
s32 cri_binder_begin_path_open(s32 a,s32*b,s32*c,s32*d){s32 x,y,z; s32 r;*d=0;if(cri_io_resolve_device(a,&x,&y)!=0){r=0;goto error;}if(cri_loader_create_secondary_wrapper(&z)!=0){r=0;goto done;}{cri_loader_set_auto_close(z,0);cri_loader_load_path(z,0,a,0LL,0LL,0,0LL);*c=y;*b=z;r=z;}done:return r;error:*d=3;goto done;}