typedef struct {s16 x,y;} PairBD;
typedef struct {u8 pad[0x95c];PairBD pos;u8 gap[12];u8 a,b,c,pad2;u16 d;} RecBD;
extern u8 dialogue_script_state[];extern PairBD D_08930A16[];
void dialogue_slot_get_position(u8 a,PairBD*out){if(a<7){out->x=((RecBD*)(dialogue_script_state+a*104))->pos.x;out->y=((RecBD*)(dialogue_script_state+a*104))->pos.y;}}
s32 dialogue_slot_is_at_anchor(u8 a,u8 b){if(a<7&&b<7){PairBD*q=&D_08930A16[b];RecBD*p=(RecBD*)(dialogue_script_state+a*104);if(p->pos.x==D_08930A16[b].x&&p->pos.y==D_08930A16[b].y)return 1;}return 0;}

/* Repeated indexed fields may keep the table address live and interleave offset arithmetic. */
void dialogue_slot_move_to_anchor(u8 a,u8 b){if(a<7&&b<7){((RecBD*)(dialogue_script_state+a*104))->pos.x=D_08930A16[b].x;((RecBD*)(dialogue_script_state+a*104))->pos.y=D_08930A16[b].y;}}
void dialogue_slot_reset_position(u8 a){if(a<7){((RecBD*)(dialogue_script_state+a*104))->pos.x=D_08930A16[a].x;((RecBD*)(dialogue_script_state+a*104))->pos.y=D_08930A16[a].y;((RecBD*)(dialogue_script_state+a*104))->a=255;((RecBD*)(dialogue_script_state+a*104))->b=255;((RecBD*)(dialogue_script_state+a*104))->c=255;((RecBD*)(dialogue_script_state+a*104))->d=255;}}