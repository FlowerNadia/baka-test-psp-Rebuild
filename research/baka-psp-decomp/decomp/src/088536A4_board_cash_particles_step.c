typedef s32 (*CB)(void*,s16,s32);
s32 libc_abs_s32(s16);
typedef struct {u8 pad[8];s16 vx,vy,y;u8 z[2];u8 active;s8 life;s16 alpha;s8 delay;u8 tail[3];} Rec;
typedef struct {u8 pad[72];CB cb;} Callbacks;
extern Callbacks D_0893C00C;
typedef struct {u8 pad[14];u8 z[2];} Slot;
extern Slot board_cash_particle_state[];
s32 board_cash_particles_step(void) {
 Rec *p; u8 *q; s32 done=1,i=0; s8 t;
 if(i<((u8*)board_cash_particle_state)[4]){
 do {

 if(((Rec*)((u8*)board_cash_particle_state+i*16))->active){
 t=--((Rec*)((u8*)board_cash_particle_state+i*16))->delay; done=0;
 if(t<=0){
 ((Rec*)((u8*)board_cash_particle_state+i*16))->delay=0; ((Rec*)((u8*)board_cash_particle_state+i*16))->vy++;
 if(D_0893C00C.cb(board_cash_particle_state[i].z,((Rec*)((u8*)board_cash_particle_state+i*16))->vy,128)){
 if(libc_abs_s32(((Rec*)((u8*)board_cash_particle_state+i*16))->vy)<2) ((Rec*)((u8*)board_cash_particle_state+i*16))->life=0;
 else ((Rec*)((u8*)board_cash_particle_state+i*16))->vy=(s32)((f32)(s16)(s32)(f32)((Rec*)((u8*)board_cash_particle_state+i*16))->vy*-0.8f);
 }
 ((Rec*)((u8*)board_cash_particle_state+i*16))->y+=((Rec*)((u8*)board_cash_particle_state+i*16))->vx; t=--((Rec*)((u8*)board_cash_particle_state+i*16))->life;
 if(t<=0){ ((Rec*)((u8*)board_cash_particle_state+i*16))->life=0; ((Rec*)((u8*)board_cash_particle_state+i*16))->active=0; }
 else if(((Rec*)((u8*)board_cash_particle_state+i*16))->life<15) ((Rec*)((u8*)board_cash_particle_state+i*16))->alpha=((Rec*)((u8*)board_cash_particle_state+i*16))->life*255/15;
 }
 }
 i++;
 }while(i<((u8*)board_cash_particle_state)[4]); }
 return done;
}
