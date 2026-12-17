typedef struct {u8 pad[9];u8 kind;u16 value;} Stat;
typedef struct {u8 pad[40];Stat *stat;} Actor;
typedef struct {u8 pad[20];void (*set)(s32);u32 (*calc)(u16);u8 gap[52];s32 (*get)(void);} API;
extern API D_0893C00C;
extern u32 D_0893EC48[];
Actor *battle_get_fighter(s32);
s32 battle_opposite_side(s32);
u32 battle_get_character_stat(u8,s32);
s32 battle_compute_damage(u8 id,u8 flag) {
 Actor *a,*b;u8 k,l;u32 x,y,z,q,r,t;f32 base,result;
 a=battle_get_fighter(id);
 b=battle_get_fighter(battle_opposite_side(id));
 k=a->stat->kind;l=b->stat->kind;
 D_0893C00C.set(D_0893C00C.get());
 q=D_0893C00C.calc(a->stat->value)/10U;
 x=D_0893EC48[0];z=D_0893EC48[2];y=D_0893EC48[1];
 r=battle_get_character_stat(k,3);t=battle_get_character_stat(l,4);
 base=(f32)((x+a->stat->value*y/100U+q)*r)/100.0f;
 result=base-base*(f32)t/100.0f;
 if(flag)result=result*(f32)z/100.0f;
 return (s32)result;
}