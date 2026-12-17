typedef struct {s32 a,b,c,d,e,f,g,h,i; s32 pad[3];} Params2A;
extern s32 cri_fs_validate_config(Params2A*);
extern s32 cri_fs_count_secondary_handles(Params2A*,s32*);
extern s32 cri_binder_calc_pool_work_size(s32,s32),cri_group_loader_work_size(s32,s32),cri_group_loader_extra_handle_count(s32),cri_io_handle_pool_work_size(s32),cri_loader_calculate_work_size(s32*,s32*),cri_stdio_calc_work_size(s32,s32*),cri_writer_calc_work_size(s32,s32,s32*);
extern void cri_report_error_code(s32,const char*,s32);
extern char D_08951920[];
s32 cri_fs_calculate_work_size(Params2A *p,s32 *out){
struct {Params2A def; struct {s32 a,b,c,d;} cfg; s32 x,y,z,w;} v; s32 n,a,b,c,r;
if(!out){cri_report_error_code(0,D_08951920,-2);return -2;}
if(!p){v.def.a=0;v.def.b=16;v.def.c=16;v.def.d=2;v.def.e=16;v.def.f=0;v.def.g=16;v.def.h=16;v.def.i=256;p=&v.def;}
r=cri_fs_validate_config(p);if(r)return r;
n=p->i>28?p->i:28;
cri_fs_count_secondary_handles(p,&v.x);
a=cri_binder_calc_pool_work_size(p->b+p->g,n);
v.cfg.a=0;v.cfg.b=0;v.cfg.c=0;
v.cfg.a=p->c;v.cfg.b=v.x;v.cfg.c=n;
r=cri_loader_calculate_work_size((s32*)&v.cfg,&v.y);if(r)return r;
b=cri_group_loader_work_size(p->d,cri_group_loader_extra_handle_count(p->d));
c=cri_io_handle_pool_work_size(p->h);
r=cri_stdio_calc_work_size(p->e,&v.z);if(r)return r;
r=cri_writer_calc_work_size(p->e+p->f,n,&v.w);if(r)return r;
*out=a+v.y+b+c+v.z+v.w+8;return 0;
}