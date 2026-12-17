typedef struct {u8 pad[5];u8 mode;u8 pad6[12];s16 x;} State3;
extern State3 D_08B0FEF8;
u8 battle_recenter_fighters(void){s32 x;if(D_08B0FEF8.mode==1){x=D_08B0FEF8.x+6;D_08B0FEF8.x=x;if((s16)x>=0){D_08B0FEF8.x=0;return 1;}}else{x=D_08B0FEF8.x-6;D_08B0FEF8.x=x;if((s16)x<=0){D_08B0FEF8.x=0;return 1;}}return 0;}