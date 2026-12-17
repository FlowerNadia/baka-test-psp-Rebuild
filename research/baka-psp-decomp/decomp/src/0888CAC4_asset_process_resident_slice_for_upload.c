extern s32 asset_resident_offsets[],asset_resident_base;
extern void texture_upload_palette(void *,s32);
extern void texture_slot_upload(u32,s32,s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void *,s32,s32);
extern u8 D_154000[];
typedef struct{u8 data[36];} Rec;
extern Rec D_0895C230[];
typedef void (*Copy)(s32,s32,s32);
extern struct{Copy f[27];}D_0893C00C;
void texture_upload_resident_palette(s32 a,void *b){s32 n=asset_resident_offsets[a&255];texture_upload_palette(b,asset_resident_base+n);}
void asset_process_resident_slice_for_upload(s32 a,u32 b,s32 c){Copy copy=D_0893C00C.f[16];s32 n=asset_resident_offsets[a&255];copy(asset_resident_base+n,c,3);if(b>=(u32)D_154000 && b<=0xBC00U)texture_slot_upload(b,0x400,c);}
void sprite_bind_resource_11(s32 a){s32 n=a&255;sprite_set_active_resource(n);texture_bind_with_offsets(&D_0895C230[n],1,1);}
void sprite_bind_resource_00(s32 a){s32 n=a&255;sprite_set_active_resource(n);texture_bind_with_offsets(&D_0895C230[n],0,0);}