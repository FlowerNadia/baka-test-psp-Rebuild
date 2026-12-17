typedef s32 (*CB)(void);
extern CB scene_api[], fade_api[];
extern u8 savedata_work[];
extern void savedata_reset_work(void), savedata_alloc_buffers(s32), asset_reset_load_steps(void);
void savedata_init_load_flow(void) {
    u8 status;
    scene_api[9]();
    savedata_reset_work();
    savedata_alloc_buffers(0);
    asset_reset_load_steps();
    fade_api[7]();
    status = 1;
    if (scene_api[18]() == 9) {
        status = 2;
    }
    savedata_work[0x864] = status;
}