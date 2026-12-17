typedef struct {s32 a,b,c;} Triple3;
typedef struct {u8 pad[0x190];s32 value;} Obj3;
extern u64 cpk_get_toc_size(void*),cpk_get_gtoc_size(void*),cpk_get_itoc_size(void*);
extern s32 cpk_toc_work_size(void*),cpk_gtoc_work_size(void*),cpk_itoc_work_size(void*);
extern void cri_fs_get_mount_config(void*,void*);
extern s32 cpk_mount_compute_work_breakdown(Triple3*,Triple3*,s32);
void cpk_mount_get_work_sizes(Obj3 *obj,s32 *a,s32 *b,s32 *c,s32 *d){
Triple3 in,out;u8 info[32];s32 n,r;u8 *p;
in.c=0;in.a=0;in.b=0;out.c=0;out.a=0;out.b=0;
if(obj){p=(u8*)obj+0x28;
if(cpk_get_toc_size(p))in.b=cpk_toc_work_size(p);
if(cpk_get_gtoc_size(p))in.c=cpk_gtoc_work_size(p);
if(cpk_get_itoc_size(p))in.a=cpk_itoc_work_size(p);
n=obj->value;
}else{cri_fs_get_mount_config(obj,info);n=*(s32*)(info+24);}
r=cpk_mount_compute_work_breakdown(&out,&in,n);
if(a)*a=r;if(b)*b=out.b;if(d)*d=out.a;if(c)*c=out.c;
}