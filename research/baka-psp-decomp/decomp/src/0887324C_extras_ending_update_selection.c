extern u8 extras_menu_state[];extern void anim_counter_load_preset(void*,s32,s32);extern u16 extras_ending_row_index(u8,u8);
typedef struct{u8 pad[0x2ce];u8 a,b;u8 pad2[6];u16 v;} S;
void extras_ending_update_selection(s32 a){S*p=(S*)extras_menu_state;if(a&255)anim_counter_load_preset((u8*)p+0x2a8,8,0);p->v=extras_ending_row_index(p->a,p->b);}