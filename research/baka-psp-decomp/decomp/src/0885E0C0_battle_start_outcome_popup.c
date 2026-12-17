typedef struct {u8 pad[0x2B0];u8 active,mode,flag,pad2;f32 time;s16 x,y;} StateE0;
typedef struct {u8 pad[0x14];void(*apply)(s32);s32(*range)(s32);u8 pad2[0x34];s32(*get)(void);} ApiE0;
extern StateE0 D_08B0FEF8;
extern ApiE0 D_0893C00C;
extern s8 battle_opposite_side(s32);
void battle_start_outcome_popup(s32 a,s32 b){s32 kind=a&255;u8 flag=b;D_08B0FEF8.active=1;D_08B0FEF8.time=0.0f;D_0893C00C.apply(D_0893C00C.get());if(kind==1)D_08B0FEF8.x=D_0893C00C.range(0x26)+0x52;else if(kind==0)D_08B0FEF8.x=D_0893C00C.range(0x26)+0x12E;D_08B0FEF8.mode=battle_opposite_side(kind);D_08B0FEF8.y=D_0893C00C.range(0x14)+0x76;D_08B0FEF8.flag=flag;}