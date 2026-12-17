typedef struct { u8 pad[0x9b0]; s16 x,y,z,w; } Rec;
extern u8 dialogue_script_state[];
extern u16 script_resolve_slot_selector(u16);
extern void script_slot_set_mode_value(u16,u16,s16);
void script_slot_set_rgb(u16 a,s16 b,s16 c) { if(a<7) { ((Rec*)(dialogue_script_state+a*104))->x=b; ((Rec*)(dialogue_script_state+a*104))->y=c; } }
void script_slot_set_offset(u16 a,s16 b,s16 c) { if(a<7) { ((Rec*)(dialogue_script_state+a*104))->z=b; ((Rec*)(dialogue_script_state+a*104))->w=c; } }
void script_slots_set_rgb(u16 a,s16 b,s16 c) { s32 i; if(a==65535) { for(i=2;i<7;i++) script_slot_set_rgb(i,b,c); } else { i=script_resolve_slot_selector(a); if(i<7) script_slot_set_rgb(i,b,c); } }
void script_slots_set_mode_value(u16 a,u16 b,s16 c) { s32 i; if(a==65535) { for(i=2;i<7;i++) script_slot_set_mode_value(i,b,c); } else { i=script_resolve_slot_selector(a); if(i<7) script_slot_set_mode_value(i,b,c); } }