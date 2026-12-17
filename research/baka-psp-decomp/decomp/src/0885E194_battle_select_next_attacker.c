typedef struct {u8 id;u8 pad[0x17];f32 x,y;u8 pad20[6];s16 time;void *p;u8 pad2c[0x10];} Fade;
typedef struct {u8 pad0[4];u8 flag,cur;u8 pad6[0x1a];u8 sel,prev;u8 pad22[0x1ea];Fade f[2];} State;
extern State D_08B0FEF8;extern u8 board_player_table[];
extern void battle_set_pose_pair(s32,s32);extern void battle_init_round_state(void);extern void battle_clear_state(void);
extern void *items_get_or_default(void*,s32);extern u8 battle_roll_attacker(void);
extern s32 battle_step(void);extern s32 (*pad_api[])(s32);
void battle_reset_fighter_transforms(void){D_08B0FEF8.f[0].x=0.f;D_08B0FEF8.f[1].x=0.f;D_08B0FEF8.f[0].y=1.f;D_08B0FEF8.f[1].y=1.f;D_08B0FEF8.f[0].time=60;D_08B0FEF8.f[1].time=60;battle_set_pose_pair(402,402);}
void battle_init(s32 a,s32 b){s32 x=a&255,y=b&255;battle_clear_state();D_08B0FEF8.f[0].id=x;D_08B0FEF8.f[1].id=y;D_08B0FEF8.f[0].p=items_get_or_default(board_player_table,x);D_08B0FEF8.f[1].p=items_get_or_default(board_player_table,y);D_08B0FEF8.flag=1;D_08B0FEF8.prev=255;battle_init_round_state();}
void battle_select_next_attacker(void){u8 old=D_08B0FEF8.cur;D_08B0FEF8.cur=battle_roll_attacker();D_08B0FEF8.prev=old;D_08B0FEF8.sel=D_08B0FEF8.sel==D_08B0FEF8.f[0].id?D_08B0FEF8.f[1].id:D_08B0FEF8.f[0].id;}
s32 battle_update(void){s32 i,r;if(pad_api[5](0)&512){for(i=0;i<2;i++){r=battle_step();if(r)return r;}return 0;}return battle_step();}
