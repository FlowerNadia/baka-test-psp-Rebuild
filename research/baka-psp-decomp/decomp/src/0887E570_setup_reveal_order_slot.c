typedef struct AnimE570 {s16 unused,value;} AnimE570;
typedef struct StateE570 {u8 pad0[0x37],count,pad38[12],ids[4],pad48[0x60a],state,pad653[9],map[4],flags0[4],flags1[4],pad668[12];s16 alpha[4],fade0[4],fade1[4];AnimE570 anim[13];} StateE570;
typedef struct OpsE570 {void *pad[18];s32(*step)(s16*,s32,s32);} OpsE570;
extern OpsE570 D_0893C00C;
extern StateE570 setup_scene_state;
extern void setup_set_character_animation(u8,s32);
s32 setup_reveal_order_slot(u8 index){
 u8 slot;
 if(index>=setup_scene_state.count)return 1;
 slot=setup_scene_state.map[index];
 switch(setup_scene_state.state){
 case 0:setup_scene_state.state=1;break;
 case 1:
 setup_scene_state.anim[slot].value+=5;
 setup_scene_state.alpha[slot]=((77-setup_scene_state.anim[slot].value)*255)/77;
 if(setup_scene_state.alpha[slot]<0)setup_scene_state.alpha[slot]=0;
 if(setup_scene_state.anim[slot].value>=77){
 setup_scene_state.anim[slot].value=77;
 setup_scene_state.alpha[slot]=0;
 setup_scene_state.flags0[slot]=0;setup_scene_state.flags1[slot]=1;
 setup_set_character_animation(setup_scene_state.ids[slot],0);setup_scene_state.state=2;
 }break;
 case 2:
 setup_scene_state.anim[slot].value++;
 if(setup_scene_state.anim[slot].value>=83){
 setup_scene_state.anim[slot].value=83;setup_set_character_animation(setup_scene_state.ids[slot],5);setup_scene_state.state=3;
 }break;
 case 3:if(D_0893C00C.step(&setup_scene_state.fade1[index],16,255))setup_scene_state.state=4;break;
 case 4:if(D_0893C00C.step(&setup_scene_state.fade0[index],16,255))setup_scene_state.state=5;break;
 default:setup_scene_state.state=0;return 1;
 }
 return 0;
}