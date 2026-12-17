extern u8 D_08B0FEF8[],D_0893EBE8[];
s32 battle_opposite_side(u8 a){if(a==1)return 0;return 1;}
void*battle_get_fighter(u8 a){if(a==1)return D_08B0FEF8+0x248;return D_08B0FEF8+0x20c;}
u8 battle_get_character_stat(u8 a,u8 b){return D_0893EBE8[a*8+b];}
void battle_append_damage(u8 a,u16 b){u16*p=(u16*)((u8*)battle_get_fighter(a)+0x2c);s32 i;for(i=0;i<5;i++,p++){if(*p==65535){*p=b;break;}}}