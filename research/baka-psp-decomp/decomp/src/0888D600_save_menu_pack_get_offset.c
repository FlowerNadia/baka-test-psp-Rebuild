extern s32 save_menu_pack_offsets[];
s32 save_menu_pack_get_offset(s32 arg0){s32 index=arg0&0xffff;switch(index<10){case 0:return 0;default:return save_menu_pack_offsets[index];}}