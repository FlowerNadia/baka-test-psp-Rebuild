typedef struct {char pad[0x18];void (*end)(void);void (*update)(void);} CB;
extern CB scene_api;extern u8 asset_load_state;
typedef struct {char pad[0x20];s32 flags;} Obj;
extern Obj *sprite_resource_table;
extern void dialog_bind_palette_slice(void),asset_reset_load_steps(void),asset_copy_resident_64(s32,s32),texture_upload_resident_palette(s32,Obj*);
extern s32 dialog_bind_texture_slice(void),texture_upload_resident_slices_step(s32,Obj*);
s32 texture_init_resident_assets_step(void){
scene_api.update();
switch(asset_load_state){
case 0:texture_upload_resident_palette(20,sprite_resource_table);sprite_resource_table->flags=0x800;dialog_bind_palette_slice();asset_load_state++;break;
case 1:if(texture_upload_resident_slices_step(3,sprite_resource_table))asset_load_state++;break;
case 2:if(dialog_bind_texture_slice())asset_load_state++;break;
default:asset_reset_load_steps();asset_copy_resident_64(29,192);asset_load_state=0;scene_api.end();return 1;
}
scene_api.update();return 0;
}