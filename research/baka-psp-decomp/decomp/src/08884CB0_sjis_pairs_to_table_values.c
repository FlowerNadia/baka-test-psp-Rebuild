/* identical to sjis_pairs_to_glyphs (matched), with its names changed by decompdecomp */
extern s32 sjis_lookup_table_value(u16);
s32 sjis_pairs_to_table_values(u16 *dst, u16 *src, s32 count) {
 s32 i=0;
 u16 *p=src;
 for(;i<count;i++){
  s32 c=*p;
  c=sjis_lookup_table_value((u16)(((c&0xFF00)>>8)|((c&0xFF)<<8)));
  if((u16)c==0xFFFF) return 0;
  *dst++=c;
  p++;
 }
 return 1;
}