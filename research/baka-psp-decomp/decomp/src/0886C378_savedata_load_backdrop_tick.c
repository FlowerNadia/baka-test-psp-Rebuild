extern s32 texture_upload_region(s32,u8*),texture_upload_palette(s32,u8*);
extern s32 asset_load_group6_step(s32,u8*),asset_decode_slice_step(u8*,u8*,s32),asset_group6_sector_offset(s32),save_menu_pack_get_offset(s32),savedata_pack4_get_offset(s32);
typedef struct {u8 pad[0x290];s32 handle;} A;
typedef struct {u8 pad[0x48];s32 (*get)(void);} B;
extern A sprite_resource_table; extern B scene_api; extern u8 D_000D8000[]; typedef struct {u8 pad[0x840];u8 state;} C; extern C savedata_work;
extern u8 *asset_shared_scratch;
s32 savedata_load_backdrop_tick(void) {
 s32 kind, mode, state; u8 *pos;
 mode=scene_api.get();
 if(mode==11){kind=4; pos=asset_shared_scratch+(s32)D_000D8000;}
 else if(mode==12){kind=3;pos=asset_shared_scratch+(s32)D_000D8000;}
 else return 1;
 pos-=asset_group6_sector_offset(kind);
 state=savedata_work.state;
 switch(state){
 case 0:
 if(asset_load_group6_step(kind,pos)){texture_upload_palette(sprite_resource_table.handle,pos);savedata_work.state++;}
 break;
 case 1:
 if(mode==11)pos+=savedata_pack4_get_offset(9);else pos+=save_menu_pack_get_offset(9);
 if(asset_decode_slice_step(pos,asset_shared_scratch,0x8800)){texture_upload_region(sprite_resource_table.handle,asset_shared_scratch);savedata_work.state++;}
 break;
 default:savedata_work.state=0;return 1;
 }
 return 0;
}
