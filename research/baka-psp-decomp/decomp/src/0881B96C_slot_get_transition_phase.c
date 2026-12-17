typedef struct {u8 pad[0x34];s32 value;u8 tail[0x48];} Entry;
extern Entry D_0896AC30[];
s32 slot_get_transition_phase(s32 a){s32 i=a&255;switch(i<7){default:return D_0896AC30[i].value;case 0:return 0;}}