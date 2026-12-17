typedef struct State {
    u8 pad0[2], v2, pad3;
    u8 a[4], b[4], sumA, sumB, totalA, totalB;
    u8 mode;
    u8 pad11[7];
    s16 x, y, z, alpha;
    s32 pad20, owner;
    u8 anim[20];
} State;

extern State snapshot_menu_state;
extern struct Other { u8 pad[0x100]; s16 value; } text_capture_state;
extern struct API { u8 pad[0x48]; s32 (*get)(void); } scene_api;

extern void memset(void *, s32, s32);
extern u8 snapshot_validate_slot(u8, u8);
extern u8 snapshot_get_last_index(u8);
extern void text_capture_reset(void);
extern void snapshot_set_preview_mode(u8);
extern void anim_counter_load_preset(void *, u8, u8);
extern void save_bind_preview_textures(void);

void snapshot_menu_init(s32 owner, s32 mode, u8 kind) {
    s32 i;
    memset(&snapshot_menu_state, 0, 60);
    snapshot_menu_state.v2 = 0;
    for (i = 0; i < 3; i++) {
        snapshot_menu_state.a[i] = snapshot_validate_slot(0, (u8)i);
        snapshot_menu_state.b[i] = snapshot_validate_slot(1, (u8)i);
        snapshot_menu_state.sumA += snapshot_menu_state.a[i];
        snapshot_menu_state.sumB += snapshot_menu_state.b[i];
    }
    snapshot_menu_state.totalA = snapshot_get_last_index(0);
    snapshot_menu_state.totalB = snapshot_get_last_index(1);
    if (scene_api.get() != 3) {
        text_capture_reset();
        text_capture_state.value = scene_api.get();
    }
    snapshot_set_preview_mode(kind);
    if (mode == 1) {
        snapshot_menu_state.mode = 0;
        snapshot_menu_state.x = 176;
        snapshot_menu_state.y = 0;
        snapshot_menu_state.z = 38;
    } else {
        snapshot_menu_state.mode = 1;
        snapshot_menu_state.x = 0;
        snapshot_menu_state.y = 38;
        snapshot_menu_state.z = 92;
    }
    snapshot_menu_state.alpha = 255;
    snapshot_menu_state.owner = owner;
    anim_counter_load_preset(snapshot_menu_state.anim, 7, 1);
    save_bind_preview_textures();
}
