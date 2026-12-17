typedef struct {s32 value;u8 pad[11];u8 flags;u8 gap[4];f32 x,y;u8 gap2[1];u8 counter;} Item625;
typedef struct {f32 x,y,z;} Vec625;
extern void board_player_snap_to_tile(Item625*);
extern Vec625 board_player_movement_delta(Item625*);
s32 board_player_has_any_flags(Item625*p,s32 mask){s32 m=mask&255;return (p->flags&m)!=0;}
void board_player_update_flags(volatile Item625*p,s32 mask,s32 on){s32 m=mask&255;u8 f=p->flags;if(on&255){s32 v=f|m;p->flags=v;p->flags=v&255;return;}else {s32 v=f&~m;p->flags=v;p->flags=v&255;}}
void board_player_set_cash(volatile s32*p,s32 v){s32 n=9999999;*p=v;if(n>=v)n=v;*p=n;}
s32 board_player_step_movement(Item625*p){Vec625 v;if(p->counter++>=20){board_player_snap_to_tile(p);return 1;}v=board_player_movement_delta(p);p->x+=v.x;p->y+=v.y;return 0;}