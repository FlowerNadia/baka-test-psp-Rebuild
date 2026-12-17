typedef void (*CB)(void);
typedef struct { CB init,update,exit; } Ops;
typedef struct { Ops *ops; s32 a,b; } Entry;
typedef struct { Entry *entries; s16 cur,prev,old,count; s32 timer; s32 unk10; s32 ticks; } State;
extern State scene_manager;extern CB game_runtime_api[];extern s32 (*pad_api[])(void);extern void scene_reset_to_boot(void);
void scene_main_loop(void){((void (*)(s32))game_runtime_api[3])(2);for(;;){game_runtime_api[4]();if(scene_manager.prev!=scene_manager.cur){scene_manager.timer=16;scene_manager.entries[scene_manager.prev].ops->exit();scene_manager.prev=scene_manager.cur;scene_manager.entries[scene_manager.cur].ops->init();}if(scene_manager.entries&&scene_manager.entries[scene_manager.cur].ops)scene_manager.entries[scene_manager.cur].ops->update();if(pad_api[10]()&&!scene_manager.timer)scene_reset_to_boot();scene_manager.ticks++;game_runtime_api[6]();}}