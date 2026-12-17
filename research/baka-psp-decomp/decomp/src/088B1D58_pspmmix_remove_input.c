typedef struct{ s8 state,active; s16 pad;s32 count; s32 slots[32];s32 pad88[2];s32 levels[32][2];} Slots;
static inline void clear_slot(Slots*p,u32 i){if(i<32){((Slots*)((u32)p+(i<<2)))->slots[0]=0;p->count--;}}
void pspmmix_remove_input(Slots*p,u32 i){if(p)clear_slot(p,i);}