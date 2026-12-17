extern u16 *jis_to_unicode_table;
u32 jis_to_unicode_or_default(u32 a,u32 b) { u32 t=*(u16 *)(((a&65535)<<1)+(u32)jis_to_unicode_table); if(!t)t=b; return t; }