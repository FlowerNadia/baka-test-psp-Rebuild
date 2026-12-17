extern void (*scene_api[])(void);
extern void (*fade_api[])(void);
typedef struct {u8 pad[0x40];u16 a,b;u8 p44,flag;u8 tail[42];} Config;
typedef struct {u8 pad[0xb8];u16 a,b;u8 pbc[12];u16 x,y;u32 pcc,last;u8 tail[40];} State;
extern Config game_runtime_flags;
extern State options_scene_state;
extern void memset(void*,s32,u32),asset_reset_load_steps(void);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void title_work_clear(void){
u16 a,b;
scene_api[9]();
memset(&options_scene_state,0,252);
a=game_runtime_flags.a;b=game_runtime_flags.b;
options_scene_state.a=a;
options_scene_state.b=b;
if(options_scene_state.a>=10)options_scene_state.a=0xffff;
if(options_scene_state.b>0)options_scene_state.b=0xffff;
if(!game_runtime_flags.flag){fade_api[7]();options_scene_state.x=64;options_scene_state.y=14;}
else {options_scene_state.x=0;options_scene_state.y=0;}
asset_reset_load_steps();
game_runtime_flags.flag=1;options_scene_state.last=0;
}