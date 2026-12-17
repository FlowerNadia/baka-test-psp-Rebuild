typedef struct { u8 pad[0x14]; u16 field14; u8 rest[13]; u8 phase; } Scene;
typedef struct { u8 pad[0x160]; void *handle; } Assets;
extern Scene extras_menu_state;
extern Assets sprite_resource_table;
extern u8 *asset_shared_scratch;
extern s32 extras_pack_get_offset(s32);
extern s32 asset_decode_slice_step(void*,void*,s32);
extern void texture_upload_region(void*,void*);
extern void texture_upload_palette(void*,void*);
extern void extras_init_gallery_controls(void);
extern void render_gallery_title_rows(void);
extern void extras_gallery_refresh_noop(s32);
s32 extras_gallery_enter_tick(void) { if(extras_menu_state.phase==0) { u8 *base=asset_shared_scratch+0x70000; if(asset_decode_slice_step(base+extras_pack_get_offset(15),asset_shared_scratch,0x8800)) { texture_upload_region(sprite_resource_table.handle,asset_shared_scratch); base=asset_shared_scratch+0x70000; { s32 offset=extras_pack_get_offset(3); texture_upload_palette(sprite_resource_table.handle,base+offset); } extras_menu_state.phase++; } return 0; } extras_menu_state.phase=0; extras_init_gallery_controls();render_gallery_title_rows();extras_gallery_refresh_noop(3);extras_menu_state.field14=0;return 1; }