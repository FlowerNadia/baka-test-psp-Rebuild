typedef struct {u8 pad[0x34];s32 value;u8 pad2[0x15];u8 flag;u8 pad3[0x32];} Item;
extern Item D_0896AC30[];
extern s32 libc_abs_s32(s32);
s32 slot_get_transition_phase(u8 a){if(a<7)return D_0896AC30[a].value;return 0;}
u32 slot_get_transition_alpha(u8 a){if(a<7)return (u32)(libc_abs_s32(D_0896AC30[a].value)*255)>>8;return 0;}
s32 slot_get_negative_phase_alpha(u8 a){if(a<7){if(D_0896AC30[a].value<0)return slot_get_transition_alpha(a);}return 0;}
s32 slot_get_flagged_transition_alpha(u8 a){if(a<7){if(D_0896AC30[a].flag)return slot_get_transition_alpha(a);}return 0;}