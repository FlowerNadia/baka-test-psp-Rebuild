typedef struct {u8 pad[0x28];u8*data;} Obj;
extern Obj*battle_get_fighter(s32);extern s32 battle_get_character_stat(u8,s32);extern s32 battle_opposite_side(s32);
typedef struct {u8 pad[0x14];void(*set)(s32);s32(*compute)(s32);u8 pad2[0x34];s32(*get)(void);} Ops;
extern Ops D_0893C00C;extern u8 D_08B0FEF8[];
s32 battle_roll_attacker(void){Obj*a=battle_get_fighter(1);Obj*b=battle_get_fighter(0);s32 x=battle_get_character_stat(a->data[9],0);s32 y=battle_get_character_stat(b->data[9],0);s32 n,z;D_0893C00C.set(D_0893C00C.get());z=D_0893C00C.compute(x+y);n=0;if(x>=(z&0xffff))n=1;if(D_08B0FEF8[5]==n&&D_08B0FEF8[0x21]==n)n=battle_opposite_side(n);return n;}
