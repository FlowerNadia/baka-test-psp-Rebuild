typedef struct {u8 pad[0x25];u8 changed,group,index,selection;u8 pad29[3];u16 value,entry;u8 category;u8 pad31[7];u16 selections[20];} Select;
extern Select extras_menu_state;
extern void (*extras_menu_callbacks[])(void);
s32 extras_gallery_get_image_id(u8,u8,s32);
u16 extras_gallery_row_index(u8,u8);
void extras_step_selection(u8*,s32,s32);
void sound_play_rotating_effect(s32);void extras_gallery_refresh_noop(s32);
u8 extras_gallery_step_unlocked_row(s8 direction) {
 u8 old=extras_menu_state.selection; s32 i; s32 value; u8 *p;
 if(direction>0) {for(i=extras_menu_state.entry+1;i<20;i++){if(extras_gallery_get_image_id(extras_menu_state.category,(u8)i,0)<86)break;}}
 else {for(i=extras_menu_state.entry-1;i>=0;i--){if(extras_gallery_get_image_id(extras_menu_state.category,(u8)i,0)<86)break;}}
 p=&extras_menu_state.index;
 do {
 if(direction>0)extras_step_selection(p,20,1);
 else extras_step_selection(p,20,-1);
 extras_menu_state.entry=extras_gallery_row_index(extras_menu_state.group,extras_menu_state.index);
 }while(extras_gallery_get_image_id(extras_menu_state.category,(u8)extras_menu_state.entry,0)>=86);
 extras_menu_state.entry=extras_gallery_row_index(extras_menu_state.group,extras_menu_state.index);
 extras_menu_callbacks[5]();
 value=extras_gallery_get_image_id(extras_menu_state.category,(u8)extras_menu_state.entry,0);
 extras_menu_state.selections[extras_menu_state.category]=(u8)extras_menu_state.selection;
 if(extras_menu_state.value!=value) {
 extras_menu_state.value=value;sound_play_rotating_effect(5);
 if(old!=extras_menu_state.selection)extras_gallery_refresh_noop(3);
 extras_menu_state.changed=0;return 1;
 }
 return 0;
}