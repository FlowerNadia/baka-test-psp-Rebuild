typedef struct {s32 value;u8 pad[11];u8 flags;u8 gap[4];f32 x,y;u8 gap2[1];u8 counter;} Item625;
typedef union {struct{f32 x,y,z;};s32 words[3];} Vec625;
extern void board_player_snap_to_tile(Item625*);
extern void board_player_movement_delta(Vec625*,Item625*);
s32 board_player_has_any_flags(Item625*p,s32 mask){s32 m=mask&255;return (p->flags&m)!=0;}
void board_player_update_flags(volatile Item625*p,s32 mask,s32 on){mask&=255;u8 f=p->flags;if(on&255){mask=f|mask;p->flags=mask;p->flags=mask&255;return;}else {mask=f&~mask;p->flags=mask;p->flags=mask&255;}}
void board_player_set_cash(volatile s32*p,s32 v){s32 old=v;v=9999999;*p=old;if(v>=old)v=old;*p=v;}
s32 board_player_step_movement(Item625*p){Vec625 v,tmp;if(p->counter++>=20){board_player_snap_to_tile(p);return 1;}board_player_movement_delta(&tmp,p);v=tmp;p->x+=v.x;p->y+=v.y;return 0;}