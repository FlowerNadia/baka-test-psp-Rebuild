typedef struct {u8 pad[17];u8 step;} LoadState8;
typedef struct {void *ptr;u8 pad[12];} Resource8;
extern LoadState8 board_scene_state;extern u8 *asset_shared_scratch;extern u8 D_00044000;extern Resource8 sprite_resource_table[];
extern s32 asset_load_group6_step(s32,void*),asset_decode_slice_step(void*,void*,s32),board_ui_pack_get_offset(s32);
extern void asset_reset_load_steps(void),texture_upload_palette(void*,void*),texture_upload_region(void*,void*);
static inline void attach8(s32 idx,s32 n){u8 *p=asset_shared_scratch+(u32)&D_00044000;s32 o=board_ui_pack_get_offset(n);u8 *address=(u8*)((u32)p+(u32)o);texture_upload_palette(sprite_resource_table[idx].ptr,address);}
s32 board_load_ui_sheets_step(void){
 s32 state=board_scene_state.step;u8 *base;s32 offset;void *address;
 if((u32)state<9){base=asset_shared_scratch+(u32)&D_00044000;switch(state){
 case 0:if(asset_load_group6_step(13,base)){asset_reset_load_steps();board_scene_state.step++;}break;
case 1:offset=board_ui_pack_get_offset(11);if(asset_decode_slice_step(base+offset,asset_shared_scratch,40960)){
attach8(57,0);
texture_upload_region(sprite_resource_table[57].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 2:offset=board_ui_pack_get_offset(12);if(asset_decode_slice_step(base+offset,asset_shared_scratch,40960)){
attach8(58,1);
texture_upload_region(sprite_resource_table[58].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 3:offset=board_ui_pack_get_offset(13);if(asset_decode_slice_step(base+offset,asset_shared_scratch,18432)){
attach8(59,2);
texture_upload_region(sprite_resource_table[59].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 4:offset=board_ui_pack_get_offset(14);if(asset_decode_slice_step(base+offset,asset_shared_scratch,45056)){
attach8(55,3);
attach8(56,4);
texture_upload_region(sprite_resource_table[55].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 5:offset=board_ui_pack_get_offset(15);if(asset_decode_slice_step(base+offset,asset_shared_scratch,38912)){
attach8(72,5);
texture_upload_region(sprite_resource_table[72].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 6:offset=board_ui_pack_get_offset(16);if(asset_decode_slice_step(base+offset,asset_shared_scratch,32768)){
attach8(74,6);
attach8(75,7);
texture_upload_region(sprite_resource_table[74].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 7:offset=board_ui_pack_get_offset(18);if(asset_decode_slice_step(base+offset,asset_shared_scratch,24576)){
attach8(77,9);
texture_upload_region(sprite_resource_table[77].ptr,asset_shared_scratch);board_scene_state.step++;}break;
case 8:offset=board_ui_pack_get_offset(19);if(asset_decode_slice_step(base+offset,asset_shared_scratch,32768)){
attach8(78,10);
texture_upload_region(sprite_resource_table[78].ptr,asset_shared_scratch);board_scene_state.step++;}break;
default:board_scene_state.step=0;return 1;
}}else{board_scene_state.step=0;return 1;}return 0;
}
