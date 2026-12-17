extern struct{u8 pad[0x177];u8 state;} extras_menu_state;
extern s32 asset_shared_scratch;
extern s32 sprite_resource_table[];
extern void asset_reset_load_steps(void),texture_upload_region(s32,s32),texture_upload_palette(s32,s32);
extern s32 extras_pack_get_offset(s32),asset_decode_slice_step(s32,s32,s32);
s32 extras_track_load_ui_tick(void){s32 base,offset;switch(extras_menu_state.state){case 0:extras_menu_state.state++;break;case 1:base=asset_shared_scratch+0x70000;if(asset_decode_slice_step(base+extras_pack_get_offset(0x12),asset_shared_scratch,0x6000)){texture_upload_region(sprite_resource_table[0x1C0/4],asset_shared_scratch);base=asset_shared_scratch+0x70000;offset=extras_pack_get_offset(6);texture_upload_palette(sprite_resource_table[0x1C0/4],base+offset);extras_menu_state.state++;asset_reset_load_steps();}break;default:extras_menu_state.state=0;asset_reset_load_steps();return 1;}return 0;}