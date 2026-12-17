typedef struct {
    void *f00;
    void *(*alloc)(s32, s32);
    void *f08;
    void (*free)(void *);
} AllocFuncs;
extern AllocFuncs game_heap_api;

typedef struct {
    u8 *buf;
    u8 *data;
    u8 pad8[9];
    u8 state;
} LoadWork;
extern LoadWork board_scene_state;
extern void *asset_shared_scratch;
extern u8 board_player_table[];

typedef struct {
    u8 pad[9];
    u8 idx;
} CharInfo;

extern void board_copy_player_palettes(u8, u8);
extern void board_attach_six_sprite_textures(void);
extern CharInfo *items_get_or_default(void *, u8);
extern void asset_reset_load_steps(void);
extern s32 asset_load_group6_step(s32, void *);
extern s32 asset_decode_slice_step(void *, void *, s32);
extern s32 asset_group6_sector_offset(s32);
extern s32 board_character_pack_offset(u16);
extern void libc_copy_bytes(void *, void *, s32);

s32 board_load_paired_character_textures_step(u8 a, u8 b)
{
    LoadWork *w = &board_scene_state;
    u16 idx;

    switch (w->state) {
    case 0:
        w->data = game_heap_api.alloc(asset_group6_sector_offset(0xE), 1);
        w->state++;
        break;
    case 1:
        if (asset_load_group6_step(0xE, w->data)) {
            board_copy_player_palettes(a, b);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 2:
        idx = items_get_or_default(board_player_table, a)->idx + 0x17;
        if (asset_decode_slice_step(w->data + board_character_pack_offset(idx), asset_shared_scratch, 0x8000)) {
            libc_copy_bytes(board_scene_state.buf + 0x1800, asset_shared_scratch, 0x40000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 3:
        idx = items_get_or_default(board_player_table, a)->idx + 0x20;
        if (asset_decode_slice_step(w->data + board_character_pack_offset(idx), asset_shared_scratch, 0x8000)) {
            libc_copy_bytes(board_scene_state.buf + 0x81800, asset_shared_scratch, 0x20000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 4:
        idx = items_get_or_default(board_player_table, b)->idx + 0x17;
        if (asset_decode_slice_step(w->data + board_character_pack_offset(idx), asset_shared_scratch, 0x8000)) {
            libc_copy_bytes(board_scene_state.buf + 0x41800, asset_shared_scratch, 0x40000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 5:
        idx = items_get_or_default(board_player_table, b)->idx + 0x20;
        if (asset_decode_slice_step(w->data + board_character_pack_offset(idx), asset_shared_scratch, 0x8000)) {
            libc_copy_bytes(board_scene_state.buf + 0xA1800, asset_shared_scratch, 0x20000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 6:
        if (asset_decode_slice_step(w->data + board_character_pack_offset(0x16), asset_shared_scratch, 0x5C00)) {
            libc_copy_bytes(board_scene_state.buf + 0xC1800, asset_shared_scratch, 0x17000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 7:
        if (asset_decode_slice_step(w->data + board_character_pack_offset(0x15), asset_shared_scratch, 0x8800)) {
            libc_copy_bytes(board_scene_state.buf + 0xD8800, asset_shared_scratch, 0x22000);
            asset_reset_load_steps();
            w->state++;
        }
        break;
    case 8:
        board_attach_six_sprite_textures();
        w->state++;
        break;
    default:
        if (w->data) {
            game_heap_api.free(w->data);
            w->data = NULL;
        }
        asset_reset_load_steps();
        w->state = 0;
        return 1;
    }
    return 0;
}
