extern s32 board_scene_pack_offsets[];
s32 board_scene_pack_offset(s32 a){s32 i=a&65535;switch(i<90){case 0:return 0;default:return board_scene_pack_offsets[i];}}