/* identical to gmo_free_pool1 (matched), with its names changed by decompdecomp */
void gim_pool_free(s32,s32);
void gim_free_resource(s32 a){if(!a)goto end;gim_pool_free(1,a);end:;}
typedef struct{u32 a,b;u32 *p;}GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 c,u32 v){u32*p=D_08AE9C88->p;*p++=(c<<24)|v;D_08AE9C88->p=p;}
void gu_set_texture_lod_slope(f32 a){union{f32 f;u32 u;}v;v.f=a;emit(0xD0,v.u>>8);}
s32 sceGeUnsetCallback(s32);s32 sceKernelDeleteEventFlag(s32);
extern s32 D_08AE9C10[],D_08AE9C40[];
typedef s32(*Callback)(s32,s32,s32);
typedef struct{s32 a,b;Callback c,d;}Callbacks;
extern volatile Callbacks D_08AEA178;
s32 gu_terminate(void){s32 r=0x80000001;if(!D_08AE9C40[0])goto done;{sceKernelDeleteEventFlag(D_08AE9C10[11]);sceGeUnsetCallback(D_08AE9C40[8]);D_08AE9C10[11]=-1;r=0;D_08AE9C40[8]=-1;D_08AE9C40[18]=0;D_08AE9C40[0]=0;}done:return r;}
void gu_install_buffer_hooks(s32 a,s32 b,Callback c,Callback d){D_08AEA178.a=a;D_08AEA178.d=d;D_08AEA178.c=c;D_08AEA178.b=b;c(D_08AE9C40[9],D_08AE9C40[15],D_08AE9C40[16]);d(D_08AE9C40[9],D_08AE9C40[11],D_08AE9C40[10]);}