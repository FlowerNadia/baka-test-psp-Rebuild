typedef struct{u8 p[10];u16 value;u8 state;s8 count;u8 p2[2];u8 slots[4];u8 p3[12];u8 queue[3];} Obj27;
void board_player_set_battle_points(Obj27*p,s32 a){s32 v=a&65535;if(v>=10001)v=10000;p->value=v;}
s32 board_player_get_checkpoint(u8 *p,u8 a){s32 i=a;p+=16;if(i<4)return p[i];return 0;}
void board_player_tick_effect(Obj27*p){s32 v=p->count;if(v>0){v--;p->count=v;if((s8)v==0)p->state=255;}}
void *libc_copy_bytes(void*,const void*,s32);
void board_player_record_roll(Obj27*p,u8 a){s32 i,found=1;for(i=0;i<3;i++){if(!((Obj27*)((u32)p+i))->queue[0])break;}if(i<3)((Obj27*)((u32)p+i))->queue[0]=a;else{libc_copy_bytes(p->queue,p->queue+1,2);p->queue[2]=a;}}