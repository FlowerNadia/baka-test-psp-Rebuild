s32 slot_cache_lookup_address(u8, s16);
s32 slot_find_cached_block(u8 a, u16 b) { switch(a<7) {case 0:return 0;default:return slot_cache_lookup_address(a,(s16)b);} }