typedef struct {u8 pad[20];u8 state;u8 pad2[0x123];s32 a,b;} LoadState;
extern LoadState board_scene_state;
extern u8 scenario_session[];
extern u8 *asset_shared_scratch;
s32 party_count_valid(void*);
s32 blc_load_party_step(s32,s32);
s32 gmo_object_load_step(s32,s32,s32);
void texture_entry_upload(u16,void*,void*);
s32 board_load_map_object_texture_step(void);s32 board_upload_extra_sprites_step(void);s32 board_load_ui_sheets_step(void);s32 board_load_background_chunks_step(void);
void asset_reset_load_steps(void);
s32 asset_load_group6_step(s32,void*);s32 asset_decode_slice_step(void*,void*,s32);s32 board_scene_pack_offset(u16);
s32 board_load_assets_step(void) {
s32 i;u8 *base,*p;u16 id;
switch(board_scene_state.state){
case 0: i=0; if(gmo_object_load_step(board_scene_state.a,0,0))board_scene_state.state++;break;
case 1: if(gmo_object_load_step(board_scene_state.b,1,0))board_scene_state.state++;break;
case 2: if(blc_load_party_step(party_count_valid(scenario_session+0xD9C),1))board_scene_state.state++;break;
case 3: if(board_load_background_chunks_step())board_scene_state.state++;break;
case 4: if(board_load_ui_sheets_step())board_scene_state.state++;break;
case 5: if(board_load_map_object_texture_step())board_scene_state.state++;break;
case 6: if(asset_load_group6_step(12,asset_shared_scratch+0x40000)){asset_reset_load_steps();board_scene_state.state++;}break;
case 7:i=0;do{p=asset_shared_scratch+0x40000;if(asset_decode_slice_step(p+board_scene_pack_offset(i+45),asset_shared_scratch,0x1000)){base=asset_shared_scratch;id=i;p=base+0x40000;texture_entry_upload(id,base,p+board_scene_pack_offset(id));asset_reset_load_steps();i++;}}while(i<35);board_scene_state.state++;break;
case 8:if(board_upload_extra_sprites_step()){asset_reset_load_steps();board_scene_state.state++;}break;
default:board_scene_state.state=0;return 1;
}return 0;
}
