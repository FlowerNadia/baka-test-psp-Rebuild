typedef struct {u8 pad[94];u8 mode,pad1,index,pad2,flag;u8 pad3[13];s32 value;} Menu;
extern Menu system_menu_work;extern u8 D_08AD9F48[];
typedef struct {u8 pad[32];u16 value;u8 p[58];} Entry;
extern Entry system_menu_layouts[];
void sound_play_rotating_effect(s32);void sprite_dialog_open(u8,s32,s32,s32);
s32 system_menu_confirm_selection(void){Entry *p;if(system_menu_work.mode<2){p=&system_menu_layouts[system_menu_work.mode];if(!D_08AD9F48[system_menu_work.index]){u16 *v;sound_play_rotating_effect(0);v=(u16*)((u8*)p+system_menu_work.index*8);if(*(u16*)((u8*)v+32)<50){system_menu_work.flag=1;sprite_dialog_open(*(u16*)((u8*)v+32)&255,2,255,system_menu_work.value);return 0;}}else {sound_play_rotating_effect(3);return 0;}}else return 0;return 1;}