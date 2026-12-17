typedef struct {u8 active,state,id;u8 pad[0x29];u8 first[0x29c];u8 second[0x29c];} B044;
typedef struct {u8 pad[0x490];void *obj;} T044;
extern T044 sprite_resource_table;extern u8 *asset_shared_scratch;
s32 text_block_string_length(s32,u8);void text_block_reset(void*);void text_block_init(void*,s32,s32,s32,s32,s32);void text_block_append_string(void*,s32,u8,s16,s32);void text_block_build_texture(void*);
void asset_reset_load_steps(void);s32 asset_load_group6_step(s32,void*);s32 card_image_pack_get_offset(u16);s32 asset_decode_slice_step(void*,void*,s32);void texture_upload_palette(void*,void*);void texture_upload_region(void*,void*);
s32 card_info_prepare_tick(B044 *p,s32 arg){
 s32 id=arg&255; s32 amount=text_block_string_length(2,p->id);s32 state=p->state;u8 *base; s32 off;
 switch(state){
 case 0:
 if(asset_load_group6_step(0x10,asset_shared_scratch+0x10000)){asset_reset_load_steps();p->state++;}
 break;
 case 1:
 base=asset_shared_scratch+0x10000;off=card_image_pack_get_offset((id+0x24)&65535);
 if(asset_decode_slice_step(base+off,asset_shared_scratch,0x4000)){
 base=asset_shared_scratch+0x10000;off=card_image_pack_get_offset(id&65535);
 base+=off;
 texture_upload_palette(sprite_resource_table.obj,base);
 texture_upload_region(sprite_resource_table.obj,asset_shared_scratch);
 p->state++;
 }
 break;
 case 2:
 text_block_reset(p->first);
 text_block_init(p->first,0,14,0,0,61);
 text_block_append_string(p->first,2,p->id,(7-amount)*7+97,46);
 text_block_append_string(p->first,0,83,275,60);
 text_block_build_texture(p->first);
 text_block_reset(p->second);
 text_block_init(p->second,0,14,0,0,60);
 text_block_append_string(p->second,3,p->id,218,80);
 text_block_build_texture(p->second);
 p->state++;
 break;
 default:p->state=0;return 1;
 }
 return 0;
}