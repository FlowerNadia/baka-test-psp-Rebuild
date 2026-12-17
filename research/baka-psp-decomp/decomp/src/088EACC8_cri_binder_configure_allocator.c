extern s32 D_08AE6E0C,D_08AE6E3C,D_08AE7054,D_08AE7058;
extern char D_089525FC[],D_08AE71D0[],D_08AE71E4[];
extern void cri_binder_locked_alloc(void),cri_binder_locked_free(void);
extern void cpk_configure_allocator(s32*,void*,void*,void*,s32);
extern void cpk_set_default_allocator(void*,void*,s32);
extern void cri_cs_enter(s32);
extern void cri_cs_leave(s32);
extern void cri_report_error(s32,const char*);
s32 cri_binder_configure_allocator(void*a,void*b,s32 c){
void *x,*y;s32 z;
if(D_08AE6E0C){
cri_cs_enter(D_08AE6E3C);
if(a){cpk_configure_allocator(&D_08AE7058,D_08AE71E4,a,b,c);
cpk_set_default_allocator(cri_binder_locked_alloc,cri_binder_locked_free,D_08AE7058);
cpk_configure_allocator(&D_08AE7054,D_08AE71D0,cri_binder_locked_alloc,cri_binder_locked_free,D_08AE7058);
}else{cpk_set_default_allocator(0,0,0);cpk_configure_allocator(&D_08AE7054,D_08AE71D0,0,0,0);}

cri_cs_leave(D_08AE6E3C);return 0;
}else{cri_report_error(0,D_089525FC);return -1;}
}