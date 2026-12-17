extern u16 slot_get_current_record_id(s32);extern s32 slot_get_current_image_id(s32);extern s8 slot1_lookup_palette_param(s32);extern u16 D_08930A08[];extern s32 scenario_session,dialogue_script_state;
typedef struct{u16 now,min;} Pair;
static inline void assign(u16 value,Pair *p,u16 cap){p->now=value;if(value<cap)p->min=value;}
static inline void update(u8 index,u16 value,u16 cap){Pair *base=(Pair*)((u8*)&scenario_session+0x60);if(index<7)assign(value,(Pair*)(index*4+(u32)base),cap);}
void dialogue_sync_slot_records_to_session(void){u16 *p;s32 i=0;p=D_08930A08;do{u8 j=i;u16 v=slot_get_current_record_id(j);update(j,v,*p);i++;p++;}while(i<7);s8 c=slot1_lookup_palette_param(slot_get_current_image_id(1));*((s8*)&scenario_session+0xfc)=c;*((s8*)&dialogue_script_state+0xc6a)=c;}