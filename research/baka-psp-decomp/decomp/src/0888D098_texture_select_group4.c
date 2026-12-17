extern s32 save_menu_pack_offsets[];
typedef struct{char pad[7];u8 index;char pad8[2];u16 id;char tail[16];} State;
typedef struct{char bytes[48];} Record;
extern State asset_load_state;extern Record asset_group4_descriptors[];
void texture_bind_with_offsets(void*,s32,s32);void texture_set_selected_group4_offsets(s32,s32);s32 texture_load_group4_step(u16,void*,s32);
s32 save_menu_pack_get_offset(s32 a){s32 i=a&65535;if(i<10)return save_menu_pack_offsets[i];return 0;}
void texture_bind_selected_group4(void){texture_bind_with_offsets(asset_group4_descriptors[asset_load_state.index].bytes+12,0,0);}
void texture_select_group4(u16 a,u8 b,s32 c,s32 d){asset_load_state.id=a;asset_load_state.index=b;texture_set_selected_group4_offsets(c,d);}
s32 texture_upload_selected_group4_step(void){if(texture_load_group4_step(asset_load_state.id,&asset_group4_descriptors[asset_load_state.index],0))return 1;return 0;}