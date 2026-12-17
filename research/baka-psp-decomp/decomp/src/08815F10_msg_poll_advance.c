typedef struct {u8 p0[8];u16 step;u8 pA[14];s16 timer;u8 p1A[38];u32 flags;u8 p44[8];u16 ready,mode;u8 p50[315];u8 wait;u8 p18C[149];u8 state;u8 p222[2622];u8 done;} F15;
extern F15 dialogue_script_state;
extern u8 system_save_live[];
s32 msg_skip_held(void);s32 msg_voice_slots_finished(void);void msg_reset_advance(s32,s32);
u8 msg_poll_advance(void){
 s32 t; F15 *p=&dialogue_script_state;
 if(system_save_live[0x15ff]){
  t=p->timer-1;p->timer=t;
  if((s16)t<0){
   p->timer=0;
   if(p->wait==0 || (p->wait==1 && msg_voice_slots_finished())){
    if(p->state==0){msg_reset_advance(1,0);return 1;}
   }
  }
 }
 if(p->step>=2){
  if(p->state!=2){
   if((p->flags&0x2000)||msg_skip_held()){msg_reset_advance(1,0);return 1;}
   if(p->mode==2){
    if(p->done){msg_reset_advance(0,0);return 1;}
   }
  }
 }
 p->ready=1;
 t=p->step+1; p->step=t;
 if((u16)t>=3)p->step=3;
 return 0;
}