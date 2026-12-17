extern s32 asset_group6_sector_table;
s32 asset_group6_sector_offset(s32 a){s32 t=a&65535;do{if(t<26)break;return 0U;}while(0);return *(u16*)((u8*)(t*4+(s32)&asset_group6_sector_table)+2)<<11;}