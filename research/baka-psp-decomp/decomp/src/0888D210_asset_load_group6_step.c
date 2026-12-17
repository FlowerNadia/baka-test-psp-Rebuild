typedef struct{u16 start,size;} SoundRange;
extern SoundRange asset_group6_sector_table[26];
extern s32 asset_read_and_check_step(s32,s32,u16,s32);
s32 asset_load_group6_step(s32 a,s32 b){s32 i=a&65535;switch(i<26){case 0:return 1;default:return asset_read_and_check_step(6,b,asset_group6_sector_table[i].size,i);}}