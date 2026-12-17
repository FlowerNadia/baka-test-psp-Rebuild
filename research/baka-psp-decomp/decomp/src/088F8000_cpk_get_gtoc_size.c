extern s32 cpk_parse_toc(s32,s32,s32);
s32 cpk_load_toc(s32 a,s32 b,s32 c){return cpk_parse_toc(b,c,a);}
s64 cpk_get_gtoc_size(void *p){return *(s64*)((char*)p+0x40);}
s64 cpk_get_gtoc_offset(void *p){return *(s64*)((char*)p+0x38);}
s64 cpk_get_itoc_size(void *p){return *(s64*)((char*)p+0x30);}