typedef struct {u8 p0[5];u8 side;u8 p6[10];s8 dir;u8 p11;s16 pos,a,b;u8 flag;u8 p19[0x238-0x19];u16 t1;u8 p23a[0x274-0x23a];u16 t2;u8 p276[0x295-0x276];u8 active;s16 count;} State;
extern State D_08B0FEF8;
typedef struct {void *p0[5];void (*set)(s32);s32 (*get)(s32);void *p1[12];s32 (*test)(void*,s32,s32);s32 (*gen)(void);} Ops;
extern Ops D_0893C00C;
void battle_tick_damage_display(void){if(D_08B0FEF8.active){s32 n=D_08B0FEF8.count-1;D_08B0FEF8.count=n;if((s16)n<=0){D_08B0FEF8.t2=-1;D_08B0FEF8.t1=-1;D_08B0FEF8.count=0;D_08B0FEF8.active=0;}}}
extern s32 libc_abs_s32(s32);
u8 battle_step_knockout_motion(void){s32 d=1;if(D_08B0FEF8.side==1)d=-1;D_08B0FEF8.pos+=d*10;if(libc_abs_s32(D_08B0FEF8.pos)>=600){D_08B0FEF8.pos=d*600;return 1;}return 0;}
void battle_init_sway(void){D_08B0FEF8.flag=0;D_08B0FEF8.dir=1;D_0893C00C.set(D_0893C00C.gen());D_08B0FEF8.b=D_0893C00C.get(30)+10;D_08B0FEF8.a=0;D_08B0FEF8.b*=D_08B0FEF8.dir;}
s32 battle_step_intro_fade(void){u8 n=D_0893C00C.test((u8*)&D_08B0FEF8+0x1e,16,0);return (u8)(n+D_0893C00C.test((u8*)&D_08B0FEF8+0x290,16,0))==2;}