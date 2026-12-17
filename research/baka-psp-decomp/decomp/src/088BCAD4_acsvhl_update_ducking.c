typedef struct Obj {s32 *items; s32 handle;u8 pad[0x48];s8 state;u8 pad2[3];s32 a,b,c;} Obj;
extern s32 ACSSND_GetStat(s32);
extern s32 acssnd_is_initialized(s32);
extern s32 ACSSND_GetStatPause(s32);
extern s32 acssnd_get_ducking_role(s32);
extern void acsvhl_set_ducking_state(Obj*,s32);
extern s32 acsvhl_calc_interrupted_attack_release(Obj*);
extern s32 acsvhl_calc_interrupted_release_attack(Obj*);
extern void criEnvelopeUpdate(s32);
extern s32 acsfdr_get_state(s32);
extern void acsfdr_start_fade(s32,s32,s32,s32,s32);
void acsvhl_update_ducking(Obj *p){
 s32 i,active=0,item,x,y;
 for(i=0;i<16;i++){
 item=p->items[i];
 if(__builtin_expect(!item,0))continue;
 if(!acssnd_is_initialized(item))continue;
 {
 if(acssnd_get_ducking_role(item)==2){
 switch(ACSSND_GetStat(item)){
 case 0:case 3:case 4:break;
 case 1:case 2:if(!ACSSND_GetStatPause(item))active=1;break;
 }}}
 }

 switch(p->state){
 case 0:if(active==1){acsfdr_start_fade(p->handle,-p->c,p->a,0,0);acsvhl_set_ducking_state(p,1);}break;
 case 1:if(!active){x=acsvhl_calc_interrupted_attack_release(p);acsfdr_start_fade(p->handle,0,x,0,0);acsvhl_set_ducking_state(p,3);}
 else if(!acsfdr_get_state(p->handle))acsvhl_set_ducking_state(p,2);break;
 case 2:if(!active){acsfdr_start_fade(p->handle,0,p->b,0,0);acsvhl_set_ducking_state(p,3);}break;
 case 3:if(active==1){x=acsvhl_calc_interrupted_release_attack(p);acsfdr_start_fade(p->handle,-p->c,x,0,0);acsvhl_set_ducking_state(p,1);}
 else if(!acsfdr_get_state(p->handle))acsvhl_set_ducking_state(p,0);break;
 }
 criEnvelopeUpdate(p->handle);
}