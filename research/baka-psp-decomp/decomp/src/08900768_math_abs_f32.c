extern char D_08952568[];extern void cri_report_error_code(s32,char*,s32);extern void cri_fs_get_mount_config(s32,void*);extern s32 cpk_mount_estimate_work_size(void*,s32);
s32 cri_binder_estimate_cpk_work_size(s32 a,s32 b,s32 c,s32*d){struct {s32 b,a,c;} in;s32 out[8];if(!d){cri_report_error_code(0,D_08952568,-2);return -2;}{struct {s32 b,a,c;} tmp={b,a,c};in.b=tmp.b;in.a=tmp.a;in.c=tmp.c;}cri_fs_get_mount_config(0,out);*d=cpk_mount_estimate_work_size(&in,out[6])+0x328;return 0;}
typedef struct T{ s32 x,y,id;}T;typedef struct{s16 offset,pad;T*p;}Ref;
extern s32 runtime_rtti_find_base(s32*,s32*,T*,T*,s32,s32);
s32 runtime_dynamic_cast(s32 a,Ref*b,T*c){s32 in=a-b->offset,out,r=0;T*p=b->p;if(!c)r=in;else if(p==c||(p->id==c->id&&p->id!=0))r=in;else{out=0;if(runtime_rtti_find_base(&in,&out,p,c,0,0))r=out;}return r;}
f32 math_abs_f32(f32 a){union{f32 f;u32 u;}v;v.f=a;v.u&=0x7fffffff;return v.f;}
u32 math_isfinite_f64(f64 a){union{f64 f;u32 w[2];}v;v.f=a;return ((v.w[1]&0x7fffffff)-0x7ff00000U)>>31;}