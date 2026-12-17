typedef struct{u8 pad[0x168];u16 state;u8 q[13];u8 step;} State75;
extern State75 extras_menu_state;
extern s32 asset_shared_scratch;
extern s32 sprite_resource_table[];
extern s32 extras_pack_get_offset(s32),asset_decode_slice_step(s32,s32,s32);
extern void texture_upload_region(s32,s32),texture_upload_palette(s32,s32),extras_init_track_controls(void),render_track_title_rows(void);
s32 extras_track_enter_tick(void){s32 a,b,offset;if(extras_menu_state.step==0){a=asset_shared_scratch+0x70000;if(asset_decode_slice_step(a+extras_pack_get_offset(17),asset_shared_scratch,0x8800)){texture_upload_region(sprite_resource_table[0x58],asset_shared_scratch);b=asset_shared_scratch+0x70000;offset=extras_pack_get_offset(5);texture_upload_palette(sprite_resource_table[0x58],b+offset);extras_menu_state.step++;}return 0;}extras_menu_state.step=0;extras_init_track_controls();render_track_title_rows();extras_menu_state.state=0;return 1;}