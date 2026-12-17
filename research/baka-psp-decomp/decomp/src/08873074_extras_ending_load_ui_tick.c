extern struct {u8 pad[0x2CB];u8 state;} extras_menu_state;
extern struct {u8 pad[0x160];void *p160;u8 p164[0x7c];void *p1e0;u8 p1e4[0x1c];void *p200;} sprite_resource_table;
extern u8 *asset_shared_scratch;
void texture_upload_region(void*,void*);void texture_upload_palette(void*,void*);
void asset_reset_load_steps(void);s32 asset_decode_slice_step(void*,void*,s32);s32 extras_pack_get_offset(s32);
s32 extras_ending_load_ui_tick(void){
 u8 *base; s32 offset;
 s32 state=extras_menu_state.state;
 switch(state){
 case 0:
 base=asset_shared_scratch+0x70000;
 if(asset_decode_slice_step(base+extras_pack_get_offset(0x13),asset_shared_scratch,0x8800)){
 texture_upload_region(sprite_resource_table.p160,asset_shared_scratch);
 base=asset_shared_scratch+0x70000;
 offset=extras_pack_get_offset(7);
 texture_upload_palette(sprite_resource_table.p160,base+offset);
 extras_menu_state.state++;
 }break;
 case 1:
 base=asset_shared_scratch+0x70000;
 if(asset_decode_slice_step(base+extras_pack_get_offset(0x14),asset_shared_scratch,0x4800)){
 texture_upload_region(sprite_resource_table.p1e0,asset_shared_scratch);
 base=asset_shared_scratch+0x70000;
 offset=extras_pack_get_offset(8);
 texture_upload_palette(sprite_resource_table.p1e0,base+offset);
 extras_menu_state.state++;asset_reset_load_steps();
 }break;
 case 2:
 base=asset_shared_scratch+0x70000;
 if(asset_decode_slice_step(base+extras_pack_get_offset(0x15),asset_shared_scratch,0x6000)){
 texture_upload_region(sprite_resource_table.p200,asset_shared_scratch);
 base=asset_shared_scratch+0x70000;
 offset=extras_pack_get_offset(9);
 texture_upload_palette(sprite_resource_table.p200,base+offset);
 extras_menu_state.state++;asset_reset_load_steps();
 }break;
 default:extras_menu_state.state=0;asset_reset_load_steps();return 1;
 }return 0;
}