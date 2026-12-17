typedef struct {u8 pad[0x58];s16 level,scaled;u8 pad5c,enabled,phase,pad5f,mode;u8 rest[23];} Settings;
extern Settings sprite_dialog_state,system_menu_work;extern u8 system_menu_layouts[];
void system_menu_set_alpha(u16 a){s16 v=255;if(a<256)v=a;system_menu_work.level=v;system_menu_work.scaled=system_menu_work.level*152/255;}
void sprite_dialog_set_visible_alpha(u16 a){if(sprite_dialog_state.phase<50&&sprite_dialog_state.enabled&&a<256)sprite_dialog_state.level=a;}
u8 system_menu_find_action(u8 a,u16 b){s32 i;u8*p;if(a>=2)return 255;p=system_menu_layouts+0x1c+a*0x5c;for(i=0;i<8;i++,p+=8)if(*(u16*)p==b)return i;return 255;}