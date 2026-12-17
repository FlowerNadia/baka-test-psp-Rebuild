typedef struct{u16 a,b;}Pair;typedef struct{u8 pad0[0x60];Pair slots[7];u8 pad7C[44];Pair special;} Table;extern Table scenario_session;extern u16 D_08930A08[];
static inline s32 get_b(s32 i){i&=255;if(i<7)return scenario_session.slots[i].b;return 65535;}
static inline s32 get_a(s32 i){i&=255;if(i<7)return scenario_session.slots[i].a;return 65535;}
s32 dialogue_resolve_slot_record_id(u8 a,u16 b){s32 y=b,x=a,r=y;
if(r>=0xfff3&&y<=0xfff8){r=get_b(y-0xfff3);}
else if(y>=0xffe3&&y<=0xffe8){r=get_a(y-0xffe3);}
if(r!=65535){if(x>=3&&x<7){if(y==0xfffc)r=scenario_session.special.b;else if(y==0xffec)r=scenario_session.special.a;}
if(r!=65535&&r>=(s32)D_08930A08[x])r=65535;}return r;}