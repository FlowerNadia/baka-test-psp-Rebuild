extern s32 slot_has_character(s32,u8);extern s32 slot_find_character_3_4(u8);
static inline u8 low(s32 n){return n&0xfff;}
static inline s32 flip(s32 n){if(n==3)return 4;return 3;}
static inline s32 normalize(s32 n){if(n!=0)return n;return 65535;}
s32 script_resolve_slot_selector(u16 arg0){u16 flag; s32 v=arg0; if(v!=65535){flag=arg0&0xf000;if(flag!=0){v=slot_find_character_3_4(low(arg0));if(v==0){if(slot_has_character(6,low(arg0))==0)goto done;return 6;}if(flag&0x4000){v=flip(v);}goto done;}done:if(v==0){v=0;return v|65535;}}return v;}