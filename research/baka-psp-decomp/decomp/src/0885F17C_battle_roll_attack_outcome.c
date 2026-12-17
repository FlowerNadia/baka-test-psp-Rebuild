typedef struct {u8 pad[9];u8 id;} BattleInfo;
typedef struct {u8 pad[40];BattleInfo*info;} BattleObj;
extern BattleObj*battle_get_fighter(s32);extern u32 battle_get_character_stat(u8,s32);
typedef struct {void*p[5];void(*seed)(s32);s32(*range)(s32);void*q[13];s32(*random)(void);} BattleAPI;
extern BattleAPI D_0893C00C;
s32 battle_roll_attack_outcome(u8 a,u8 b){
BattleObj*y=battle_get_fighter(b);BattleObj*x=battle_get_fighter(a);
s32 first=battle_get_character_stat(x->info->id,1);
s32 second=battle_get_character_stat(y->info->id,2);
u32 third=battle_get_character_stat(x->info->id,5);
u16 r;
D_0893C00C.seed(D_0893C00C.random());
r=D_0893C00C.range(100);
if(r<third)goto four;
if(r>=first)goto two;
{D_0893C00C.seed(D_0893C00C.random());if((u16)D_0893C00C.range(100)>=second)goto one;return 3;}
two:return 2;
four:return 4;
one:return 1;
}