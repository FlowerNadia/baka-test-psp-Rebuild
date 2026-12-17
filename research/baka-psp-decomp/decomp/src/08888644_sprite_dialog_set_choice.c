extern u8 sprite_dialog_state[];extern u8 system_menu_work[];extern u8 system_menu_layouts[];
void sprite_dialog_set_choice(u8 a){if(a<2)sprite_dialog_state[0x60]=a;}
void system_menu_set_alpha(u16 a){s16 v=255;if(a<256)v=a;*(s16*)(system_menu_work+0x58)=v;*(s16*)(system_menu_work+0x5a)=*(s16*)(system_menu_work+0x58)*152/255;}
void sprite_dialog_set_visible_alpha(u16 a){if(sprite_dialog_state[0x5e]<50&&sprite_dialog_state[0x5d]&&a<256)*(s16*)(sprite_dialog_state+0x58)=a;}
u8 system_menu_find_action(u8 a,u16 b){s32 i;u8*p;if(a<2){p=system_menu_layouts+0x1c+a*0x5c;for(i=0;i<8;i++,p+=8)if(*(u16*)p==b)return i;}return 255;}