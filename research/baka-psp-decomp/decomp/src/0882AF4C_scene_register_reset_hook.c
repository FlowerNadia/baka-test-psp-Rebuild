typedef s32 (*Query)(s32);typedef void (*Callback)(void*);
typedef struct {Query f[12];} QTable;extern QTable game_runtime_api;
typedef struct {Callback f[10];} CTable;extern CTable game_heap_api;
typedef struct {u8 a[4];u16 field;u8 b[21];s8 last;u8 pad[4];} State;
extern volatile State scene_manager;extern volatile s32 scene_reset_hook_count,scene_reset_hook_enabled;extern Callback scene_reset_hooks[2];extern void render_reset_tile_and_vertex_state(void);
s32 scene_start_runtime(s32 a){if((a!=0) && (game_runtime_api.f[1](a)!=0))return 1;return 0;}
void scene_reset_to_boot(void){Callback*p;s32 i;scene_manager.field=0;scene_manager.last=-1;if(scene_reset_hook_enabled){i=0;if(i<scene_reset_hook_count){p=scene_reset_hooks;do{Callback f=*p;if(f)f((void*)f);i++;p++;}while(i<scene_reset_hook_count);}}game_heap_api.f[7]((void*)game_heap_api.f[7]);render_reset_tile_and_vertex_state();}
void scene_register_reset_hook(Callback a){s32 i=0;Callback*p=scene_reset_hooks;do{if(*p==a)return;i++;p++;}while(i<1);if(scene_reset_hook_count<1){scene_reset_hook_enabled=1;scene_reset_hooks[scene_reset_hook_count]=a;scene_reset_hook_count++;}}
extern u32 asset_checksum_seed,D_0893B714;
s32 asset_verify_dual_checksum(void*a,s32 n){u32 hi=D_0893B714,lo=asset_checksum_seed;u32 *p=a;u32 *ex=(u32*)((u8*)a+n-16),*ey=(u32*)((u8*)a+n-8);u32 eh=ex[1],el=ex[0],fh=ey[1],fl=ey[0];u32 yh=hi,yl=lo;s32 rem=n-16;if(rem>0)do{u32 l=p[0],h=p[1];u32 v=lo+l;p+=2;u32 l2=p[0],h2=p[1];u32 w=yl+l2;hi=(v<l)+hi+h;yh=(w<l2)+yh+h2;lo=v;yl=w;rem-=16;p+=2;}while(rem>0);if(el==lo && eh==hi && fl==yl && fh==yh)return 1;return 0;}