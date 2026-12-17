extern u8 setup_scene_state[];
extern u8 *asset_shared_scratch;
extern u8 D_00059038[];
typedef struct {u8 pad[0x640];void *r640;u8 g0[12];void *r650;u8 g1[12];void *r660;u8 g2[28];void *r680;u8 g3[28];void *r6A0;u8 g4[12];void *r6B0;} Resources3;
extern Resources3 sprite_resource_table;
void asset_reset_load_steps(void);
s32 asset_load_group6_step(s32,void*);s32 setup_pack_get_offset(s32);
s32 asset_decode_slice_step(void*,void*,s32);
void texture_upload_palette(void*,void*);void texture_upload_region(void*,void*);
void libc_copy_bytes(void*,void*,s32);
void *texture_vram_address(s32);
void blc_setup(s32);
s32 blc_load_character_step(s32,u16,s32);
#define OFS ((u32)D_00059038)
void setup_load_resources_tick(void){
u8 *p=setup_scene_state,*b; s32 i; u8 buf[0x400]; s32 v;
switch((s32)p[1]){
case 0:
if(asset_load_group6_step(10,asset_shared_scratch+OFS)){
u8 *b0,*b1,*b2,*b3,*b4,*b5;
b0=asset_shared_scratch+OFS;b0+=setup_pack_get_offset(0);texture_upload_palette(sprite_resource_table.r640,b0);
b1=asset_shared_scratch+OFS;b1+=setup_pack_get_offset(1);texture_upload_palette(sprite_resource_table.r650,b1);
b2=asset_shared_scratch+OFS;b2+=setup_pack_get_offset(2);texture_upload_palette(sprite_resource_table.r660,b2);
b3=asset_shared_scratch+OFS;b3+=setup_pack_get_offset(3);texture_upload_palette(sprite_resource_table.r680,b3);
b4=asset_shared_scratch+OFS;b4+=setup_pack_get_offset(4);texture_upload_palette(sprite_resource_table.r6A0,b4);
b5=asset_shared_scratch+OFS;b5+=setup_pack_get_offset(5);texture_upload_palette(sprite_resource_table.r6B0,b5);
p[1]++;
}break;
case 1:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(6),asset_shared_scratch,0x8800)){texture_upload_region(sprite_resource_table.r640,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 2:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(7),asset_shared_scratch,0x7000)){texture_upload_region(sprite_resource_table.r650,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 3:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(8),asset_shared_scratch,0x8000)){texture_upload_region(sprite_resource_table.r660,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 4:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(9),asset_shared_scratch,0x8000)){texture_upload_region(sprite_resource_table.r680,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 5:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(10),asset_shared_scratch,0x7800)){texture_upload_region(sprite_resource_table.r6A0,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 6:b=asset_shared_scratch+OFS;if(asset_decode_slice_step(b+setup_pack_get_offset(11),asset_shared_scratch,0xA000)){texture_upload_region(sprite_resource_table.r6B0,asset_shared_scratch);asset_reset_load_steps();p[1]++;}break;
case 7:blc_setup(1);p[1]++;break;
case 8:v=p[5];if(blc_load_character_step(v,v,1)){p[5]++;if(p[5]>=9){p[5]=0;p[1]++;}}break;
case 9:
libc_copy_bytes(buf,texture_vram_address(0x4400),0x400);
for(i=0;i<0x400;i+=4){buf[i]=0;buf[i+1]=0;buf[i+2]=0;}
libc_copy_bytes(texture_vram_address(0x6800),buf,0x400);
libc_copy_bytes(buf,texture_vram_address(0x4800),0x400);
for(i=0;i<0x400;i+=4){buf[i]=0;buf[i+1]=0;buf[i+2]=0;}
libc_copy_bytes(texture_vram_address(0x6C00),buf,0x400);
p[1]++;break;
default:setup_scene_state[0]=1;p[1]=0;break;
}}