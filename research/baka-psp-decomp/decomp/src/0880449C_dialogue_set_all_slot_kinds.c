extern u8 scenario_session[];
extern void slot_set_kind(u8,u8,s32),slot_set_alpha(u8,s32,f32);
static inline void set_kind(u8 a,u8 b){if(a<7&&b<6){scenario_session[0xc4+a]=b;slot_set_kind(a,b,0);}}
void dialogue_set_all_slot_kinds(u8 kind,u8 update){s32 i;for(i=1;i<7;i++){u8 a=i;f32 v;set_kind(a,kind);if(update==1){if(kind!=0)v=1.f;else v=0.f;slot_set_alpha(a,0,v);}}}