extern u8 D_002D6400[],D_002BE000[];
typedef struct State2 {u8 pad[0x5c4];void *p,*q,*r;u8 pad2[0x30];u16 id;u8 flag;} State2;
extern State2 extras_menu_state;extern u8 extras_return_records[];
extern void (*scene_api[])(void);
extern void (*fade_api[])(void);
typedef struct MemOps {void *x; void *(*alloc)(u32,s32);void *y;void (*free)(void*);} MemOps;
extern MemOps game_heap_api;
void memset(void*,s32,s32);
void asset_reset_load_steps(void);void scenario_reset_session(s32);void extras_restore_menu_state(void);

void scene_15_enter(void) {
 void *p; s32 flag,result;
 scene_api[9]();
 memset(&extras_menu_state,0,0x648);
 if(extras_menu_state.p){game_heap_api.free(extras_menu_state.p);extras_menu_state.p=0;}
 p=game_heap_api.alloc((u32)D_002D6400,1);
 extras_menu_state.p=p;extras_menu_state.q=p;extras_menu_state.r=(void*)((u32)p+(u32)D_002BE000);
 fade_api[7]();asset_reset_load_steps();scenario_reset_session(0);
 extras_menu_state.id=0xffff;extras_menu_state.flag=0;
 result=((s32(*)(void))scene_api[19])(); if(result==3) {flag=1;goto done;} flag=0; done:;
 if(flag)extras_restore_menu_state();
 memset(extras_return_records,0,0x1c0);
}