void sprite_set_active_resource(s32);void sprite_draw_id_at(s32,s32,s32,s32,s32);void sprite_draw_tile_at(s32,s32,s32,s32,s32,s32);void texture_bind_with_offsets(void*,s32,s32);
extern void *sprite_resource_table[]; extern u16 extras_ending_unlocked_pairs[][2];
void extras_ending_draw_thumbnail(u8 arg0,s16 arg1,s16 arg2,s32 arg3){
s32 n=arg0;
if(n<11){
if(extras_ending_unlocked_pairs[n][0]<85){
sprite_set_active_resource(32);texture_bind_with_offsets((u8*)sprite_resource_table[128]+12,0,0);
sprite_draw_tile_at(161,(n%6)*80+(n/6)*0x300000,arg1,arg2,65535,arg3);
}else{sprite_set_active_resource(30);texture_bind_with_offsets((u8*)sprite_resource_table[120]+12,0,0);sprite_draw_id_at(134,arg1,arg2,65535,arg3);}
}}