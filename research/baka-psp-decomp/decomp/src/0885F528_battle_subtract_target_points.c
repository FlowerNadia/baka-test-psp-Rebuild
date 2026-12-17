typedef struct {u8 p0,state,p2[3],id,p6[0x211-6],flag1;s16 timer1;u8 a1,b1,p216[6];s16 hp1;u8 p21e[10];f32 progress1;u8 p22c[0x24d-0x22c],flag2;s16 timer2;u8 a2,b2,p252[6];s16 hp2;u8 p25a[10];f32 progress2;} Battle;
extern Battle D_08B0FEF8;
typedef struct{u8 pad[18];s16 value;} Item;
extern Item *battle_get_fighter(u8);extern s32 battle_opposite_side(u8),battle_roll_attack_outcome(u8,s32),battle_compute_damage(u8,s32);
extern void battle_append_damage(s32,s32),battle_set_pose_pair(s32,s32);
s32 battle_get_result(void){s32 r=3;if(D_08B0FEF8.hp2==0)r=1;else if(D_08B0FEF8.hp1==0)r=2;return r;}
void battle_subtract_target_points(s32 a,s32 b){u8 id=a;u16 amount=b;s16 *p=&battle_get_fighter(id)->value;s32 n=*p-amount;*p=n;if((s16)n<0)battle_get_fighter(id)->value=0;}
s32 battle_resolve_attack(void){u8 id=D_08B0FEF8.id;s32 r=battle_roll_attack_outcome(id,battle_opposite_side(id));if(r!=2&&r!=3){s32 amount;amount=r==4;battle_get_fighter(D_08B0FEF8.id);amount=battle_compute_damage(D_08B0FEF8.id,amount)&65535;battle_subtract_target_points(battle_opposite_side(D_08B0FEF8.id),amount);battle_append_damage(battle_opposite_side(D_08B0FEF8.id),amount);}return r;}
void battle_init_entrances(void){D_08B0FEF8.state=1;D_08B0FEF8.progress1=0.f;D_08B0FEF8.progress2=0.f;D_08B0FEF8.flag1=0;D_08B0FEF8.flag2=0;D_08B0FEF8.a1=0;D_08B0FEF8.a2=0;D_08B0FEF8.b1=0;D_08B0FEF8.b2=0;D_08B0FEF8.timer1=60;D_08B0FEF8.timer2=60;battle_set_pose_pair(402,402);}