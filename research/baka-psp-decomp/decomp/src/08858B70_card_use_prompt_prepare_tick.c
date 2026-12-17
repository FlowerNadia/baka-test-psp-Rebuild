typedef struct{u8 a0,id,pad[6],state,gap[11];u8 draw[1];} State8;
typedef struct{u8 pad[0x130];s32 value;} Global8;
typedef struct{u8 pad[0x490];void*ptr;} Table8;
extern Global8 board_scene_state;extern Table8 sprite_resource_table;extern u8*asset_shared_scratch;
extern s32 text_block_string_length(s32,u8),asset_load_group6_step(s32,void*),asset_decode_slice_step(void*,void*,s32),card_image_pack_get_offset(u16);
extern void text_block_reset(s32),text_block_init(void*,s32,s32,s32,s32,s32),text_block_append_string(void*,s32,u8,s16,s16),text_block_build_texture(void*),asset_reset_load_steps(void),texture_upload_palette(void*,void*),texture_upload_region(void*,void*);
s32 card_use_prompt_prepare_tick(State8*p){
s32 n=text_block_string_length(2,p->id);s32 state=p->state;
switch(state){
case 0:
if(asset_load_group6_step(16,asset_shared_scratch+0x10000)){asset_reset_load_steps();p->state++;}
break;
case 1:{u8*base=asset_shared_scratch+0x10000;s32 offset=card_image_pack_get_offset((p->id+36)&65535);
if(asset_decode_slice_step(base+offset,asset_shared_scratch,0x4000)){
base=asset_shared_scratch+0x10000;offset=card_image_pack_get_offset(p->id&65535);
base+=offset;texture_upload_palette(sprite_resource_table.ptr,base);texture_upload_region(sprite_resource_table.ptr,asset_shared_scratch);p->state++;}break;}
case 2:{void*d;text_block_reset(board_scene_state.value);d=p->draw;
text_block_init(d,0,14,0,0,61);
text_block_append_string(d,2,p->id,(7-n)*7+97,46);
text_block_append_string(d,0,83,275,60);
text_block_append_string(d,0,58,162,204);
text_block_append_string(d,0,59,155,220);
text_block_append_string(d,0,74,292,202);
text_block_append_string(d,0,75,285,218);
text_block_append_string(d,3,p->id,218,80);text_block_build_texture(d);p->state++;break;}
default:p->state=0;return 1;
}
return 0;
}