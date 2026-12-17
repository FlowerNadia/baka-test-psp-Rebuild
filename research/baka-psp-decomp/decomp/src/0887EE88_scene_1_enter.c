typedef struct {u8 pad[0x24];void(*cb)(void);} TblA;
typedef struct {void* unused;s32(*alloc)(void*,u8);} TblB;
typedef struct {u8 pad[0x10];s32(*cb)(s32);} TblC;
typedef struct {u8 pad[0x48];void(*cb)(s16*,s32,s32);} TblD;
typedef struct {u8 pad[0xb4];u8 flag;u8 pad2[11];s32 block;} StateA;
typedef struct {u8 pad[0x64c];u8 mode;u8 pad2[4];u8 done;u8 pad3[4];s16 fade;} StateB;
extern TblA scene_api;extern TblB game_heap_api;extern TblC pad_api;extern TblD D_0893C00C;
extern StateA title_scene_state;extern StateB setup_scene_state;extern u8 game_runtime_flags[],D_2BE000[];
extern void memset(void*,s32,s32),slots_init_with_bank_base(s32,s32,s32,s32),sound_play_rotating_effect(s32);
extern void (*setup_turn_order_handlers[])(void);
void scene_1_enter(void){s32 t;scene_api.cb();memset(&title_scene_state,0,200);t=game_heap_api.alloc(D_2BE000,1);title_scene_state.block=t;slots_init_with_bank_base(17,0,t,1);if(game_runtime_flags[0x17])title_scene_state.flag=4;}
u8 setup_turn_order_tick(void){setup_turn_order_handlers[setup_scene_state.mode]();if(setup_scene_state.done)return 1;return 0;}
void setup_turn_order_confirm(void){s32 t=pad_api.cb(0);if(setup_scene_state.fade<255)D_0893C00C.cb(&setup_scene_state.fade,16,255);if(t&0x2000){sound_play_rotating_effect(0);setup_scene_state.done=1;setup_scene_state.mode=0;}}
