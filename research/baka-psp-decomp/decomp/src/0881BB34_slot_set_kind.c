typedef struct{u8 active,value;u8 pad[6];} Bank;
typedef struct{u8 pad[9];u8 selected;u8 pad2[0x32];Bank banks[2];u8 rest[0x34];} Slot;
extern Slot D_0896AC30[];
static inline void set_bank(u8 slot,s32 bank,s32 value){s32 n=slot;s32 b=bank&255;s32 v=value&255;if(n<7&&b<2){Slot*p=(Slot*)(n*128+b*8+(u8*)D_0896AC30);if(!v){p->banks[0].active=0;p->banks[0].value=0;}else{p->banks[0].active=1;p->banks[0].value=v;}}}
void slot_set_kind(u8 slot,u8 value,u8 current){if(slot>=7){s32 i=1;do{s32 b;if(current)b=D_0896AC30[i].selected&255;else b=(D_0896AC30[i].selected^1)&255;set_bank((u8)i,b,value);i++;}while(i<7);}else{s32 b;if(current)b=D_0896AC30[slot].selected&255;else b=(D_0896AC30[slot].selected^1)&255;set_bank(slot,b,value);}}