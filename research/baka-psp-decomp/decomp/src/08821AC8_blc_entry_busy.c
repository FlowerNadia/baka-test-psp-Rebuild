typedef s32 M2C_UNK;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
extern M2C_UNK blc_cache;
s32 blc_entry_busy(s32 arg0){u16 temp_4;
temp_4=M2C_FIELD((((arg0&0xffff)*0x10)+(u32)&blc_cache),u16*,0xd8);
if(temp_4!=0xffff){if((M2C_FIELD(&blc_cache,u8*,0x1a3)==0)&&(*(s32*)((temp_4*0x18)+(u32)&blc_cache)==0)){return 1;}return 0;}return 1;}