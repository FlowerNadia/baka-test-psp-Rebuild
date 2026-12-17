extern u8 savedata_work[],D_08AD87E8[];
extern u8 *asset_shared_scratch;
typedef struct {u8 pad[0x230];void *r230;u8 gap0[12];void *r240;u8 gap1[12];void *r250;u8 gap2[12];void *r260;u8 gap3[12];void *r270;u8 gap4[28];void *r290;} Resources2;
extern Resources2 sprite_resource_table;
void asset_reset_load_steps(void);s32 savedata_prepare_buffers_tick(s32);
s32 asset_load_group6_step(s32,void*);s32 save_menu_pack_get_offset(s32);
s32 asset_decode_slice_step(void*,void*,s32);
void texture_upload_palette(void*,void*);void texture_upload_region(void*,void*);
void libc_copy_bytes(void*,void*,s32);void save_menu_reset_motion(void*,void*,s32);
void save_menu_reset_animation(void);void save_menu_bind_input(void);void scenario_store_three_ranked_stats(void);void save_bind_preview_textures(void);
s32 save_menu_load_assets_tick(void){
u8 *p=savedata_work,*b; s32 i;
switch((s32)p[0x840]){
case 0:asset_reset_load_steps();p[0x840]++;
case 1:if(savedata_prepare_buffers_tick(0))p[0x840]++;break;
case 2:
if(asset_load_group6_step((p[0x864]+3)&65535,asset_shared_scratch+0x40000)){
b=asset_shared_scratch+0x40000;b+=save_menu_pack_get_offset(4);texture_upload_palette(sprite_resource_table.r290,b);
b=asset_shared_scratch+0x40000;b+=save_menu_pack_get_offset(0);texture_upload_palette(sprite_resource_table.r230,b);
b=asset_shared_scratch+0x40000;libc_copy_bytes(D_08AD87E8,b+save_menu_pack_get_offset(0),0x400);
for(i=0;i<0x400;i+=4){D_08AD87E8[i]=255;D_08AD87E8[i+1]=255;D_08AD87E8[i+2]=255;}
texture_upload_palette(sprite_resource_table.r240,D_08AD87E8);
b=asset_shared_scratch+0x40000;b+=save_menu_pack_get_offset(1);texture_upload_palette(sprite_resource_table.r250,b);
b=asset_shared_scratch+0x40000;b+=save_menu_pack_get_offset(2);texture_upload_palette(sprite_resource_table.r260,b);
b=asset_shared_scratch+0x40000;b+=save_menu_pack_get_offset(3);texture_upload_palette(sprite_resource_table.r270,b);
p[0x840]++;
}break;
case 3:b=asset_shared_scratch+0x40000;if(asset_decode_slice_step(b+save_menu_pack_get_offset(9),asset_shared_scratch,0x8800)){texture_upload_region(sprite_resource_table.r290,asset_shared_scratch);asset_reset_load_steps();p[0x840]++;}break;
case 4:b=asset_shared_scratch+0x40000;if(asset_decode_slice_step(b+save_menu_pack_get_offset(5),asset_shared_scratch,0xA000)){texture_upload_region(sprite_resource_table.r230,asset_shared_scratch);asset_reset_load_steps();p[0x840]++;}break;
case 5:b=asset_shared_scratch+0x40000;if(asset_decode_slice_step(b+save_menu_pack_get_offset(6),asset_shared_scratch,0x6000)){texture_upload_region(sprite_resource_table.r250,asset_shared_scratch);asset_reset_load_steps();p[0x840]++;}break;
case 6:b=asset_shared_scratch+0x40000;if(asset_decode_slice_step(b+save_menu_pack_get_offset(7),asset_shared_scratch,0x7800)){texture_upload_region(sprite_resource_table.r260,asset_shared_scratch);asset_reset_load_steps();p[0x840]++;}break;
case 7:b=asset_shared_scratch+0x40000;if(asset_decode_slice_step(b+save_menu_pack_get_offset(8),asset_shared_scratch,0x8000)){texture_upload_region(sprite_resource_table.r270,asset_shared_scratch);asset_reset_load_steps();p[0x840]++;}break;
default:save_menu_reset_motion(p+0x844,p+0x846,0);p[0x840]=0;save_menu_reset_animation();save_menu_bind_input();scenario_store_three_ranked_stats();save_bind_preview_textures();return 1;
}return 0;}