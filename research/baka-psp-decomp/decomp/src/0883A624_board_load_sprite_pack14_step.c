s32 asset_group6_sector_offset(s32);s32 asset_load_group6_step(s32,void*);s32 board_character_pack_offset(s32);s32 asset_decode_slice_step(void*,void*,s32);void asset_reset_load_steps(void);void board_attach_six_sprite_textures(void);void texture_upload_palette(void*,void*);void texture_upload_region(void*,void*);
typedef struct{u8 p[4];void*handle;u8 pad[9];u8 state;} LoadState;
typedef struct{void*unused;void*(*alloc)(s32,s32);void*unused8;void(*free)(void*);} AllocOps;
extern LoadState board_scene_state;extern AllocOps game_heap_api;extern void*asset_shared_scratch;extern void*sprite_resource_table[];
s32 board_load_sprite_pack14_step(void){void*p;switch(board_scene_state.state){
case 0:board_scene_state.handle=game_heap_api.alloc(asset_group6_sector_offset(14),1);board_scene_state.state++;break;
case 1:if(asset_load_group6_step(14,board_scene_state.handle)){asset_reset_load_steps();board_scene_state.state++;}break;
case 2:p=board_scene_state.handle;if(asset_decode_slice_step((u8*)p+board_character_pack_offset(41),asset_shared_scratch,0xe800)){p=board_scene_state.handle;p=(u8*)p+board_character_pack_offset(20);texture_upload_palette(sprite_resource_table[0x470/4],p);texture_upload_region(sprite_resource_table[0x470/4],asset_shared_scratch);asset_reset_load_steps();board_scene_state.state++;}break;
case 3:board_attach_six_sprite_textures();board_scene_state.state++;break;
default:if(board_scene_state.handle){game_heap_api.free(board_scene_state.handle);board_scene_state.handle=0;}asset_reset_load_steps();board_scene_state.state=0;return 1;}return 0;}