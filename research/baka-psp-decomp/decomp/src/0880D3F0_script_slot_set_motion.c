extern u8 dialogue_script_state[];
typedef struct{u8 pad[0x974];s16 x,y;u8 pad978[0x14];u16 fx;s16 zx;u16 fy;s16 zy;u8 pad994[0x24];s16 dx,dy;s8 flag;u8 pad9bd;u16 state;} R3;
#define P ((R3*)(dialogue_script_state+a*104))
void script_slot_set_motion(u16 a,s16 b,s16 c,s16 d,s16 e,u16 f){
if(a<7){if(b|d){P->x=b;P->dx=d;P->flag=(P->flag&~15)|1;P->zx=0;P->fx=f;P->state|=1;}
if(b|e){P->y=c;P->dy=e;P->flag=(P->flag&~240)|16;P->zy=0;P->fy=f;P->state|=2;}}}