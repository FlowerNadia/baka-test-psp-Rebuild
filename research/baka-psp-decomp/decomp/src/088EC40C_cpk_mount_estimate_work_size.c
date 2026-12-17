typedef struct {s32 x,y,z;} Triple;
extern s32 cpk_toc_work_size(s32),cpk_itoc_work_size(s32),cpk_gtoc_work_size(s32);
extern s32 cpk_mount_compute_work_breakdown(Triple*,Triple*,s32);
s32 cpk_mount_estimate_work_size(Triple*p,s32 a){Triple out,v;s32 t,r,sum;t=0;if(p->y>0)t=p->y+cpk_toc_work_size(0);v.y=t;t=0;if(p->x>0)t=p->x+cpk_itoc_work_size(0);v.x=t;t=0;if(p->z>0)t=p->z+cpk_gtoc_work_size(0);v.z=t;out.z=0;out.x=0;out.y=0;r=cpk_mount_compute_work_breakdown(&out,&v,a);sum=out.y+out.x+out.z;return sum>r?sum:r;}