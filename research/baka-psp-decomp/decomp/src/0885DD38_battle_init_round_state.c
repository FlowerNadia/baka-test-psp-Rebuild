extern u8 D_08B0FEF8[];
extern void battle_init_positions(void),battle_reset_fighter_transforms(void),battle_reset_idle_positions(void),battle_reset_pose_animation(void),battle_init_sway(void),battle_init_strip_particles(void);
extern s32 battle_roll_turn_factor(void);
extern void *memset(void*,s32,s32);
#define H(o) (((s16*)p)[(o)/2])
void battle_init_round_state(void){u8*p; s32 i;u16*q;u16 sentinel;battle_init_positions();p=D_08B0FEF8;
p[2]=0;H(0x21c)=((u16*)((void**)p)[0x234/4])[5];H(0x258)=((u16*)((void**)p)[0x270/4])[5];H(0x21e)=H(0x21c);H(0x25a)=H(0x258);
i=0;sentinel=0xffff;q=(u16*)p;for(;i<5;i++,q++){q[0x238/2]=sentinel;q[0x274/2]=sentinel;}
battle_reset_fighter_transforms();battle_reset_idle_positions();battle_reset_pose_animation();battle_init_sway();
H(0x222)=1;H(0x25e)=1;((u16*)p)[0x21a/2]=sentinel;((u16*)p)[0x256/2]=sentinel;p[7]=0;p[6]=battle_roll_turn_factor()*2;
p[3]=0;p[14]=0;p[15]=0;p[29]=0;p[16]=1;p[17]=0;H(18)=0;H(20)=0;H(22)=0;p[24]=0;p[25]=0;H(26)=0;p[28]=0;H(30)=0;
battle_init_strip_particles();memset(p+0x24,0,8);memset(p+0x284,0,0x38);H(0x290)=255;}