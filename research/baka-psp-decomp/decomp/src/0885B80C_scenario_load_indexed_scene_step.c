typedef struct {u8 active,ready,id,index,state;u8 pad[27];u16 voice;u8 gap[34];u8 *data;} State2;
typedef struct {u8 pad[0x4c0];void *res;} Res2;
extern State2 board_reaction_state;extern Res2 sprite_resource_table;extern u8 *asset_shared_scratch;extern char board_dialogue_no_voice_marker[];extern u8 D_00012000[];
extern void asset_reset_load_steps(void);
extern s32 asset_load_group6_step(s32,void*),board_ui_pack_get_offset(s32),asset_decode_slice_step(void*,void*,s32),scenario_load_member_step(void*,u16),libc_memcmp(void*,void*,s32);
extern void texture_upload_palette(void*,void*),texture_upload_region(void*,void*);
void scenario_load_indexed_scene_step(void){
u8 *p;u16 v;
switch(board_reaction_state.state){
case 0:asset_reset_load_steps();board_reaction_state.state++;break;
case 1:
if(asset_load_group6_step(13,asset_shared_scratch+0x40000)){
p=asset_shared_scratch+0x40000;
p+=board_ui_pack_get_offset(8);texture_upload_palette(sprite_resource_table.res,p);
asset_reset_load_steps();board_reaction_state.state++;
}break;
case 2:
p=asset_shared_scratch+0x40000;
if(asset_decode_slice_step(p+board_ui_pack_get_offset(17),asset_shared_scratch,0xa000)){
texture_upload_region(sprite_resource_table.res,asset_shared_scratch);asset_reset_load_steps();board_reaction_state.state++;
}break;
case 3:
if(scenario_load_member_step(asset_shared_scratch+0x10000,(u16)(board_reaction_state.id+0x4a))){
asset_reset_load_steps();v=65535;
if(libc_memcmp(asset_shared_scratch+0x10000,board_dialogue_no_voice_marker,16))v=*(u16*)(asset_shared_scratch+0x10000);
board_reaction_state.voice=v;
board_reaction_state.data=asset_shared_scratch+(s32)D_00012000;
board_reaction_state.data+=((s32*)board_reaction_state.data)[board_reaction_state.index];
board_reaction_state.data+=2;board_reaction_state.state++;
}break;
default:board_reaction_state.state=0;board_reaction_state.ready=1;board_reaction_state.active=2;break;
}
}