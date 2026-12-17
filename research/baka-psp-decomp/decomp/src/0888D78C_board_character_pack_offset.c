extern s32 board_character_pack_offsets;
s32 board_character_pack_offset(s32 a){a&=65535;if(a<42){return *(s32*)(a*4+(u32)&board_character_pack_offsets);}return 0;}