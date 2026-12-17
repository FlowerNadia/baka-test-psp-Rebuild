typedef struct {u8 pad[0x5C8];s32 value;u8 pad2[14];u8 state;u8 pad3[9];s16 x,y;u8 pad4[29];u8 b605,p606,b607;u8 pad5[6];u8 b60e,b60f;} G;
typedef struct{void(*f)(void);u8 pad[28];}CB;
extern G extras_menu_state;extern CB extras_menu_callbacks[];extern s32 sprite_resource_table[];extern u32 asset_shared_scratch;
extern void asset_reset_load_steps(void);
extern s32 asset_load_group6_step(s32,u32);extern s32 asset_decode_slice_step(u32,u32,s32);extern u32 extras_pack_get_offset(s32);
extern void texture_upload_region(s32,u32);extern void texture_upload_palette(s32,u32);
extern s32 extras_gallery_load_ui_tick(void);extern s32 extras_track_load_ui_tick(void);extern s32 extras_ending_load_ui_tick(void);extern s32 extras_blc_load_ui_tick(void);extern s32 extras_gallery_load_thumbnails_tick(void);
extern void slots_init_with_bank_base(s32,s32,s32,s32);
s32 extras_load_assets_tick(void){s32 i;CB*p;u32 base;
switch(extras_menu_state.state){
case 0:asset_reset_load_steps();extras_menu_state.state++;
case 1:if(asset_load_group6_step(5,asset_shared_scratch+0x70000)){extras_menu_state.state++;asset_reset_load_steps();}break;
case 2:base=asset_shared_scratch+0x70000;if(asset_decode_slice_step(base+extras_pack_get_offset(12),asset_shared_scratch,0x8800)){texture_upload_region(sprite_resource_table[84],asset_shared_scratch);base=asset_shared_scratch+0x70000;base+=extras_pack_get_offset(0);texture_upload_palette(sprite_resource_table[84],base);extras_menu_state.state++;}break;
case 3:base=asset_shared_scratch+0x70000;if(asset_decode_slice_step(base+extras_pack_get_offset(13),asset_shared_scratch,0x6400)){texture_upload_region(sprite_resource_table[96],asset_shared_scratch);base=asset_shared_scratch+0x70000;base+=extras_pack_get_offset(1);texture_upload_palette(sprite_resource_table[96],base);extras_menu_state.state++;}break;
case 4:base=asset_shared_scratch+0x70000;if(asset_decode_slice_step(base+extras_pack_get_offset(14),asset_shared_scratch,0x6400)){texture_upload_region(sprite_resource_table[100],asset_shared_scratch);base=asset_shared_scratch+0x70000;base+=extras_pack_get_offset(2);texture_upload_palette(sprite_resource_table[100],base);extras_menu_state.state++;}break;
case 5:if(extras_gallery_load_ui_tick())extras_menu_state.state++;break;
case 6:if(extras_track_load_ui_tick())extras_menu_state.state++;break;
case 7:if(extras_ending_load_ui_tick())extras_menu_state.state++;break;
case 8:if(extras_blc_load_ui_tick())extras_menu_state.state++;break;
case 9:if(extras_gallery_load_thumbnails_tick())extras_menu_state.state++;break;
default:i=0;p=extras_menu_callbacks;do{p->f();i++;p++;}while(i<4);slots_init_with_bank_base(17,1,extras_menu_state.value,1);extras_menu_state.b607=0;extras_menu_state.b605=0;extras_menu_state.b60e=0;extras_menu_state.b60f=0;extras_menu_state.state=0;extras_menu_state.x=0;extras_menu_state.y=0;return 1;
}return 0;
}