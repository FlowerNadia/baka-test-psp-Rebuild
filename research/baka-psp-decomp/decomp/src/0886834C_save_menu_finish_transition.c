extern u8 savedata_work[], system_save_live[];
extern void system_save_apply_options(s32, u8), save_resume_scene(void);
typedef struct { u8 pad[0x14]; void (*f14)(s32); u8 pad18[0x2C]; s32 (*f44)(void); } T;
extern T scene_api;

void save_menu_finish_transition(void) {
    if (savedata_work[0x877]) {
        u8 v = savedata_work[0x86C];
        u8 *p[1];
        p[0] = savedata_work;
        system_save_apply_options(1, v);
        system_save_live[0x15FC] = p[0][0x86D];
        save_resume_scene();
    } else {
        scene_api.f14(scene_api.f44());
    }
}
