typedef struct {u8 p[0x23];u8 state;} LoadState;
typedef struct {u8 p[0x1a0];s32 handle;} LoadAssets;
extern LoadState extras_menu_state;extern LoadAssets sprite_resource_table;extern u32 asset_shared_scratch;
extern void asset_reset_load_steps(void),texture_upload_region(s32,u32),texture_upload_palette(s32,u32);
extern s32 asset_decode_slice_step(u32,u32,u32);extern u32 extras_pack_get_offset(s32);
s32 extras_gallery_load_ui_tick(void){u32 p,q;switch(extras_menu_state.state){case 0:extras_menu_state.state++;asset_reset_load_steps();break;case 1:p=asset_shared_scratch+0x70000;if(asset_decode_slice_step(p+extras_pack_get_offset(16),asset_shared_scratch,0xa000)){texture_upload_region(sprite_resource_table.handle,asset_shared_scratch);q=asset_shared_scratch+0x70000;q+=extras_pack_get_offset(4);texture_upload_palette(sprite_resource_table.handle,q);extras_menu_state.state++;asset_reset_load_steps();}break;default:extras_menu_state.state=0;asset_reset_load_steps();return 1;}return 0;}