extern s32 savedata_pack4_offsets[];
s32 savedata_pack4_get_offset(s32 arg0){s32 index=arg0&0xffff;switch(index<10){case 0:return 0;default:return savedata_pack4_offsets[index];}}