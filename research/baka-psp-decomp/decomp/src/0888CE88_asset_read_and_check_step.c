typedef struct IOCallbacks{u32 pad[6];void(*finish)(void);void(*lock)(void);u32 gap[3];s32(*poll)(s32,s32);}IOCallbacks;
typedef struct IOState{u32 pad;u8 busy;u8 rest[23];}IOState;
extern IOCallbacks scene_api;extern IOState asset_load_state;extern s32 asset_read_with_timeout_step(s32,s32,s32,s32);
u8 asset_read_and_check_step(s32 a,s32 b,s32 c,s32 d){scene_api.lock();if(!asset_load_state.busy){if(asset_read_with_timeout_step(a,b,c,d))asset_load_state.busy++;}else if(scene_api.poll(b,c<<11)==1){asset_load_state.busy=0;scene_api.finish();return 1;}scene_api.lock();return 0;}