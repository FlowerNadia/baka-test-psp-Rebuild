/* Hypothesis: default valid return followed by case0 invalid return emits beqz directly and retains target jr delay slots. */
typedef struct {u8 pad[0x38];f32 value;u8 a,b;u8 tail[0x42];} Rec27;
extern Rec27 D_0896AC30[];
typedef struct {s32 z,start,x;u16 (*data)[2];s32 tail[4];} Tbl27;extern Tbl27 D_089722A0[];
extern u8 D_08958030[];
u8 slot_get_transition_flag(u8 a){s32 i=a;if(i<7)return D_0896AC30[i].tail[15];return 0;}
u16 asset_group_sector_count(u8 a,u16 b){s32 i=a;switch(i<7){default:return D_089722A0[i].data[b+D_089722A0[i].start][1];case 0:return 0;}}
s32 slot_get_palette_address_low16(u8 a){s32 i=a;if(i<7)return *(s32*)(D_08958030+i*72+((u8*)&D_0896AC30[i])[9]*36+20)&65535;return 0;}
static inline void reset27(u8 a,s32 second){s32 i=a;if(i<7){Rec27*p=(Rec27*)((u8*)&D_0896AC30[i]+second);p->value=0.0f;p->a=0;p->b=0;}}
static inline void both27(u8 a){reset27(a,0);reset27(a,8);}
void slots_reset_bank_alpha_and_kind(void){s32 i;for(i=0;i<7;i++)both27(i);}
