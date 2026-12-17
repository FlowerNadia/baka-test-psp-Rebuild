extern s32 asset_resident_offsets[],asset_resident_base,asset_shared_scratch;
extern void texture_slot_upload(s32,s32,s32);
extern void texture_upload_region(void*,s32),texture_upload_resident_palette(s32,void*);
extern s32 asset_decode_resident_slice_step(s32,s32,s32);
s32 resource_get_slice_ptr(s32 a){s32 n=asset_resident_offsets[a&255];return asset_resident_base+n;}
void asset_copy_resident_1024(s32 a,s32 b){s32 n=asset_resident_offsets[a&255];texture_slot_upload(b,1024,asset_resident_base+n);}
void asset_copy_resident_64(s32 a,s32 b){s32 n=asset_resident_offsets[a&255];texture_slot_upload(b,64,asset_resident_base+n);}
s32 texture_upload_resident_slices_and_palette_step(s32 a,u8 b,s32*p){if(asset_decode_resident_slice_step(a&255,asset_shared_scratch,p[1])){texture_upload_region(p,asset_shared_scratch);texture_upload_resident_palette(b,p);return 1;}return 0;}