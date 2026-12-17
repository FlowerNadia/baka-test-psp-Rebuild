extern s32 script_resolve_slot_selector(u16);
extern void script_slot_set_mode_value(s32,u16,s16);
void script_slots_set_mode_value(u16 a,u16 b,s16 c){s32 i;if(a==65535){for(i=2;i<7;i++)script_slot_set_mode_value((u16)i,b,c);}else{s32 n=script_resolve_slot_selector(a);if(n<7)script_slot_set_mode_value(n,b,c);}}