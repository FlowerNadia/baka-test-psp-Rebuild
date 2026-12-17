typedef struct {u8 *base;u8 pad[6];u8 state;} StateA69;
typedef struct {u8 pad[0x2A0];void *resource;} ResA69;
extern StateA69 *install_menu_work_ptr;
extern ResA69 sprite_resource_table;
extern void *asset_shared_scratch;
extern u8 asset_load_group6_step(s32,void*),asset_decode_slice_step(void*,void*,s32);
extern s32 install_menu_pack_get_offset(s32);
extern void texture_upload_palette(void*,void*),texture_upload_region(void*,void*),savedata_reset_preparation(void);
s32 install_menu_load_backdrop_tick(void){
 switch(install_menu_work_ptr->state){
 case 0:
 if(asset_load_group6_step(8,install_menu_work_ptr->base)){
 u8 *base=install_menu_work_ptr->base;
 void *data=base+install_menu_pack_get_offset(0);
 texture_upload_palette(sprite_resource_table.resource,data);
 install_menu_work_ptr->state++;
 }break;
 case 1:{
 u8 *base=install_menu_work_ptr->base;
 if(asset_decode_slice_step(base+install_menu_pack_get_offset(1),asset_shared_scratch,0x8800)){
 texture_upload_region(sprite_resource_table.resource,asset_shared_scratch);
 install_menu_work_ptr->state++;
 }}break;
 case 2:install_menu_work_ptr->state++;break;
 default:savedata_reset_preparation();install_menu_work_ptr->state=0;return 1;
 }return 0;
}