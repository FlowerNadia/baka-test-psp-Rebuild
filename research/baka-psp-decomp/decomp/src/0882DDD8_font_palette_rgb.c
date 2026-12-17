extern s32 font_palette_primary;extern s32 D_00FFFFFF;
s32 font_palette_rgb(s32 arg0){s32 temp_4;temp_4=arg0&255;if(temp_4<16){return *(s32*)((temp_4*4)+(s32)&font_palette_primary)&(s32)&D_00FFFFFF;}return 0;}
s32 font_color_group_rgb(s32 arg0){s32 temp_4;temp_4=arg0&255;if(temp_4<5){return *(s32*)((temp_4*12)+(s32)&font_palette_primary+4)&(s32)&D_00FFFFFF;}return 0;}