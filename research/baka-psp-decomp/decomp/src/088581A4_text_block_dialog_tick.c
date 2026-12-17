typedef struct{u8 state,pad[12],result;} Dialog;
typedef s32(*Callback)(void*,s32,s32);
extern Callback D_0893C00C[];
extern u8 text_block_poll_response(Dialog*);
u8 text_block_dialog_tick(Dialog*p){switch(p->state){case 0:if(D_0893C00C[18]((u8*)p+4,16,255))p->state=1;break;case 1:p->result=text_block_poll_response(p);if(p->result)p->state=2;break;case 2:if(D_0893C00C[19]((u8*)p+4,16,0))p->state=3;break;default:p->state=0;return p->result;}return 0;}