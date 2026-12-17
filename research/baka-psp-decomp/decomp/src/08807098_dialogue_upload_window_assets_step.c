typedef struct { u8 pad[0xC5E]; u16 phase; } ScriptPhase;
typedef struct { u8 pad[0x60]; void *handle; } Resources;
extern ScriptPhase dialogue_script_state;
extern Resources sprite_resource_table;
extern s32 texture_upload_resident_slices_step(s32,void*);
extern void texture_upload_resident_palette(s32,void*);
extern void asset_reset_load_steps(void);
extern u8 D_00018000[],D_00028000[];
extern void dialogue_set_texture_offsets(s32,void*,s32,void*);
s32 dialogue_upload_window_assets_step(void) {
switch(dialogue_script_state.phase) {
case 0: { s32 command=4; void *value=sprite_resource_table.handle; if(texture_upload_resident_slices_step(command,value)) { texture_upload_resident_palette(27,sprite_resource_table.handle); dialogue_script_state.phase++; asset_reset_load_steps(); } } break;
case 1: dialogue_script_state.phase++; break;
default: dialogue_script_state.phase=0; asset_reset_load_steps(); dialogue_set_texture_offsets(0x10000,D_00018000,0x20000,D_00028000); return 1;
} return 0;
}
