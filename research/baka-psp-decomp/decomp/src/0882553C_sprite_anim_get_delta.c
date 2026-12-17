extern void libc_copy_bytes(void*,const void*,s32);
extern u8 dialog_bar_counter_default[];
extern s32 dialog_bar_counters[2][5];
extern s32 sprite_anim_slots[][7];
void dialog_bar_copy_counter_default(void*p){libc_copy_bytes(p,dialog_bar_counter_default,20);}
void dialog_bar_reset_counter(u8 n){if(n<2)dialog_bar_copy_counter_default(dialog_bar_counters[n]);}
s32 sprite_anim_get_delta(u8 n){return sprite_anim_slots[n][2]*sprite_anim_slots[n][1];}
s32 dialog_bar_get_counter_value(u8 n){if(n<2)return dialog_bar_counters[n][0];return 0;}