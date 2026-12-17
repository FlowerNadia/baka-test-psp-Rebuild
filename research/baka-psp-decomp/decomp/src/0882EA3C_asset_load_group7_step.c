#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
typedef s32 M2C_UNK;
s32 asset_read_and_check_step(M2C_UNK,s32,u16,s32);
extern M2C_UNK asset_group7_sector_table,group7_anim_state;
s32 asset_load_group7_step(s32 arg0) {
s32 temp_4;
temp_4=arg0&0xFFFF;
if(temp_4>=6) {
return 1;
}
return asset_read_and_check_step(7,M2C_FIELD(&group7_anim_state,s32*,0x10),M2C_FIELD(((temp_4*4)+(u32)&asset_group7_sector_table),u16*,2),temp_4);
}