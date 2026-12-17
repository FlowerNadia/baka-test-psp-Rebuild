typedef struct {u8 active,state,pad[2],ready,pad5,id,other;u8 rest[4];} State;
typedef struct {u8 pad[0x6f0];void *first;u8 pad6f4[12];void *second;} Table;
extern State D_0896ABF0;extern Table sprite_resource_table;extern u8 *asset_shared_scratch;extern u8 D_00048000[];
extern void blc_setup(s32);extern void asset_reset_load_steps(void);extern s32 asset_load_group6_step(s32,void*);extern s32 asset_group6_pack25_get_offset(s32);
extern void texture_upload_palette(void*,void*);extern s32 asset_decode_slice_step(void*,void*,u32);extern void texture_upload_region(void*,void*);
extern s32 blc_load_character_step(u8,s32,s32);extern void blc_build_character_frame(u8,u8,s32);
typedef struct {s32 value;} Offset;
static inline void apply(Table*t,u8*b,Offset o){s32 n=o.value;texture_upload_palette(t->first,b+n);}
void scene24_load_prompt_assets_step(void) {
 switch(D_0896ABF0.state) {
 case 0:{u8 next=1;blc_setup(1);asset_reset_load_steps();D_0896ABF0.state=next;}
 case 1:
 if(asset_load_group6_step(25,asset_shared_scratch+(u32)D_00048000)) {
 u8 *base=asset_shared_scratch+(u32)D_00048000;s32 off=asset_group6_pack25_get_offset(0);
 {Offset o;o.value=off;apply(&sprite_resource_table,base,o);}
 base=asset_shared_scratch+(u32)D_00048000;off=asset_group6_pack25_get_offset(1);
 texture_upload_palette(sprite_resource_table.second,base+off);
 asset_reset_load_steps();D_0896ABF0.state=2;
 }break;
 case 2: {
 u8 *base=asset_shared_scratch+(u32)D_00048000;s32 off=asset_group6_pack25_get_offset(2);
 if(asset_decode_slice_step(base+off,asset_shared_scratch,0x8800)) {texture_upload_region(sprite_resource_table.first,asset_shared_scratch);asset_reset_load_steps();D_0896ABF0.state=3;}
 }break;
 case 3: {
 u8 *base=asset_shared_scratch+(u32)D_00048000;s32 off=asset_group6_pack25_get_offset(3);
 if(asset_decode_slice_step(base+off,asset_shared_scratch,0x5000)) {texture_upload_region(sprite_resource_table.second,asset_shared_scratch);asset_reset_load_steps();D_0896ABF0.state=4;}
 }break;
 case 4:
 if(blc_load_character_step(D_0896ABF0.other,D_0896ABF0.other & 0xff,1)) {blc_build_character_frame(D_0896ABF0.other,D_0896ABF0.id,1);D_0896ABF0.state=5;}
 break;
 default:D_0896ABF0.active=2;D_0896ABF0.state=0;D_0896ABF0.ready=1;
 }
}
