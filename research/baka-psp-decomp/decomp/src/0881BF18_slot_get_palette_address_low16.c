extern s32 D_08958030, D_0896AC30;
typedef struct { char pad[20]; s32 v; } RecBF;
s32 slot_get_palette_address_low16(s32 a) {
s32 t=a&255;
do { if(t<7) break; return 0; } while(0);
return ((RecBF *)(t*72 + (*(u8 *)(t*128+(s32)&D_0896AC30+9))*36+(s32)&D_08958030))->v &65535;
}