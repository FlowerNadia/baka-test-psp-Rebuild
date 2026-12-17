typedef struct {u8 p[17];u8 index;} LoadState27;extern LoadState27 board_scene_state;
typedef struct {s32 a,b,c,d;} Resource27;extern Resource27 sprite_resource_table[];
extern s32 asset_shared_scratch;
s32 board_scene_pack_offset(u16);s32 asset_decode_slice_step(s32,s32,s32);void texture_upload_palette(s32,s32);void texture_upload_region(s32,s32);void asset_reset_load_steps(void);
static inline void bind27(s32 id,s32 data){texture_upload_palette(*(s32*)((id<<4)+(s32)sprite_resource_table),data);}
static inline void load27(s32 id,s32 data){texture_upload_region(sprite_resource_table[id].a,data);}
u8 board_upload_extra_sprites_step(void){
    s32 n = board_scene_state.index;
    if (n < 10) {
        s32 base = asset_shared_scratch + 0x40000;
        if (asset_decode_slice_step(base + board_scene_pack_offset(n + 0x50), asset_shared_scratch, 0x1000)) {
            s32 id = n + 0x2c;
            s32 offset;
            base = asset_shared_scratch + 0x40000;
            offset = board_scene_pack_offset(n + 0x23);
            bind27(id, base + offset);
            load27(id, asset_shared_scratch);
            asset_reset_load_steps();
            board_scene_state.index++;
        }
        return 0;
    }
    board_scene_state.index = 0;
    return 1;
}