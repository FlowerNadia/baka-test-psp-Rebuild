/* Hypothesis: integer byte address fixes accidental4x pointer scaling and operand order; default-first switch preserves both returns. */
extern s32 card_image_pack_offsets;
s32 card_image_pack_get_offset(s32 arg0){
 s32 i=arg0&65535;
 switch(i<72){default:return *(s32*)((i*4)+(u32)&card_image_pack_offsets);case 0:return 0;}
}