typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_089730B0;

extern Struct_089730B0 scene_manager;

void scene_request_change(s32 arg0) {
    if (arg0 < scene_manager.unkA) {
        s16 prev = scene_manager.unk4;
        scene_manager.unk4 = arg0;
        scene_manager.unk6 = prev;
        scene_manager.unk8 = prev;
    }
}
