typedef struct {
    u8 pad0[0x8];
    void *unk08;
    void *unk0C;
    u8 pad10[0x3C];
    void *unk4C;
    void *unk50;
    void *unk54;
    void *unk58;
    void *unk5C[8];
    void *unk7C;
    u8 pad80[0x44];
    void *unkC4;
    void *unkC8;
    u8 padCC[0x5C];
    void *unk128;
    void *unk12C;
    void *unk130;
    void *unk134;
    void *unk138;
    void *unk13C;
} Struct_08AEF040;

typedef struct {
    u8 pad0[0xDA0];
    u16 unkDA0;
} Struct_08AED0B0;

typedef struct {
    void *unk0;
    void *(*alloc)(s32, s32);
} Struct_0893BE50;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0xC];
} Struct34;

extern Struct_08AEF040 board_scene_state;
extern Struct_08AED0B0 scenario_session;
extern Struct_0893BE50 game_heap_api;

extern void *game_heap_free(s32);
extern void gmo_object_reset(void *);
extern s32 board_map_object_id(u8, u8);
extern s32 board_map_object_count(u8);
extern void board_reset_route_choice(void *);
extern void exam_reset_state(void *);
extern void board_map_anim_reset(void *);
extern void board_map_anim_start(void *, u8);
extern void board_step_voice_reset(void *);
extern void board_cpu_landing_tree_reset(void *);
extern void board_cpu_card_plan_reset(void *);
extern void board_round_event_init(void *);
extern void text_block_reset(void *);
extern void card_use_reset(void *);
extern void card_draw_reset(void *);
extern void card_draw_init_id_list(void *);
extern void board_player_reset(void *);
extern void board_minimap_init(void *);
extern void board_sidebar_init(void *);
extern void runtime_construct_array_without_cleanup(void *, s32, s32, void *);
extern void board_cpu_prediction_construct(void *);

void board_allocate_scene_objects(void) {
    s32 count;
    s32 i;
    u8 *p29c;
    u8 *p;
    u8 *p8;
    Struct34 *p34;
    u8 *pc8, *p128, *p12c, *pc4;

    board_scene_state.unk130 = (p29c = game_heap_free(0x29C)) != NULL ? (text_block_reset(p29c), (void *)p29c) : NULL;
    board_scene_state.unk134 = (p29c = game_heap_free(0x29C)) != NULL ? (text_block_reset(p29c), (void *)p29c) : NULL;
    board_scene_state.unk4C = (p = game_heap_free(0x21C)) != NULL ? (runtime_construct_array_without_cleanup(p + 0xC, 0xC, 0x2C, board_cpu_prediction_construct), board_cpu_card_plan_reset(p), (void *)p) : NULL;
    board_scene_state.unk50 = (p = game_heap_free(4)) != NULL ? (board_step_voice_reset(p), (void *)p) : NULL;
    board_scene_state.unk54 = (p = game_heap_free(0x234)) != NULL ? (board_player_reset(p + 0xC), board_cpu_landing_tree_reset(p + 8), board_reset_route_choice(p), (void *)p) : NULL;
    board_scene_state.unk58 = (p = game_heap_free(0x2C0)) != NULL ? (text_block_reset(p + 0x14), board_round_event_init(p), (void *)p) : NULL;

    count = board_map_object_count((u8)scenario_session.unkDA0);
    for (i = 0; i < count; i++) {
        board_scene_state.unk5C[i] = (p8 = game_heap_free(8)) != NULL ? (board_map_anim_reset(p8), (void *)p8) : NULL;
        board_map_anim_start(board_scene_state.unk5C[i], (u8)board_map_object_id((u8)scenario_session.unkDA0, (u8)i));
    }

    board_scene_state.unk7C = (p = game_heap_free(0x14)) != NULL ? (board_minimap_init(p), (void *)p) : NULL;
    board_scene_state.unk138 = (p34 = game_heap_free(0x34)) != NULL ? (p34->unk24 = 0, gmo_object_reset(p34), (void *)p34) : NULL;
    board_scene_state.unk13C = (p34 = game_heap_free(0x34)) != NULL ? (p34->unk24 = 0, gmo_object_reset(p34), (void *)p34) : NULL;
    board_scene_state.unkC8 = (pc8 = game_heap_free(4)) != NULL ? (board_sidebar_init(pc8), (void *)pc8) : NULL;
    board_scene_state.unk128 = (p128 = game_heap_free(0x5D8)) != NULL ? (text_block_reset(p128 + 0x2C), text_block_reset(p128 + 0x2C8), card_draw_reset(p128), card_draw_init_id_list(p128), *(u8 *)(p128 + 6) = 0xFF, (void *)p128) : NULL;
    board_scene_state.unk12C = (p12c = game_heap_free(0x2B0)) != NULL ? (text_block_reset(p12c + 0x14), card_use_reset(p12c), (void *)p12c) : NULL;
    board_scene_state.unkC4 = (pc4 = game_heap_free(0x74)) != NULL ? (exam_reset_state(pc4), (void *)pc4) : NULL;

    board_scene_state.unk08 = game_heap_api.alloc(0x2AD000, 1);
    board_scene_state.unk0C = game_heap_api.alloc(0x40400, 1);
}
