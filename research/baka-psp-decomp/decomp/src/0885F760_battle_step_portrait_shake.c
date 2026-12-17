typedef struct {u8 p0[14];u8 active,frame;u8 p10[13];u8 tick;u8 p1e[12];s16 angle;u8 p2c[0x21c-0x2c];s16 x,tx;u8 p220[0x258-0x220];s16 y,ty;u8 p25c[0x284-0x25c];u8 small,big,p286;s8 dir;} State;
extern State D_08B0FEF8;
typedef struct{u8 p[0x20];s16 y;} Item;extern Item*battle_get_fighter(s32);
extern s32 (*pad_api[])(s32);typedef struct{u8 p[0x4c];s32(*step)(s16*,s32,s32);} Steps;extern Steps D_0893C00C;
void battle_step_pulse_phase(void){s16 v;if(D_08B0FEF8.active){v=D_08B0FEF8.angle+2;D_08B0FEF8.angle=v;if(v>=128)D_08B0FEF8.angle=0;}}
void battle_step_pose_animation(void){if(++D_08B0FEF8.tick>=6){D_08B0FEF8.tick=0;if(++D_08B0FEF8.frame>=3)D_08B0FEF8.frame=0;}}
s32 battle_step_displayed_points(void){s32 a;if(pad_api[5](0)&0x200){D_08B0FEF8.y=D_08B0FEF8.ty;D_08B0FEF8.x=D_08B0FEF8.tx;}a=D_0893C00C.step(&D_08B0FEF8.y,0x24,D_08B0FEF8.ty);return ((a+D_0893C00C.step(&D_08B0FEF8.x,0x24,D_08B0FEF8.tx))&255)==2;}
u8 battle_step_portrait_shake(u8 a){Item*p=battle_get_fighter(a);s16 y;if(++D_08B0FEF8.big>=15){D_08B0FEF8.big=15;y=-36;if(a==1)y=260;p->y=y;return 1;}if(++D_08B0FEF8.small>=3){D_08B0FEF8.small=0;p->y+=D_08B0FEF8.dir*4;D_08B0FEF8.dir=-D_08B0FEF8.dir;}return 0;}