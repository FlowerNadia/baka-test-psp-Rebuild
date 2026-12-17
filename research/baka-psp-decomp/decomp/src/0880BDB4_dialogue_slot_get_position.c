typedef struct {s16 x,y;} PairBD;
typedef struct {u8 pad[0x95c];s16 x,y;u8 gap[12];u8 a,b,c,pad2;u16 d;} RecBD;
extern u8 dialogue_script_state[];extern PairBD D_08930A16[];
void dialogue_slot_get_position(u8 a,PairBD*out){if(a<7){out->x=((RecBD*)(dialogue_script_state+a*104))->x;out->y=((RecBD*)(dialogue_script_state+a*104))->y;}}
s32 dialogue_slot_is_at_anchor(u8 a,u8 b){if(a<7&&b<7){RecBD*p=(RecBD*)(dialogue_script_state+a*104);PairBD*q=&D_08930A16[b];if(p->x==q->x&&p->y==q->y)return 1;}return 0;}
void dialogue_slot_move_to_anchor(u8 a,u8 b){if(a<7&&b<7){RecBD*p=(RecBD*)(dialogue_script_state+a*104);PairBD*q=&D_08930A16[b];p->x=q->x;p->y=q->y;}}
void dialogue_slot_reset_position(u8 a){if(a<7){RecBD*p=(RecBD*)(dialogue_script_state+a*104);PairBD*q=&D_08930A16[a];p->x=q->x;p->y=q->y;p->a=255;p->b=255;p->c=255;p->d=255;}}