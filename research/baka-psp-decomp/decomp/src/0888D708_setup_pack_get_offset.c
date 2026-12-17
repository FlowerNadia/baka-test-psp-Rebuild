extern s32 setup_pack_offsets[12];
s32 setup_pack_get_offset(s32 a){s32 i=a&65535;switch(i<12){case 0:return 0;default:return setup_pack_offsets[i];}}