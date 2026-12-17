typedef struct {u8 ready,state,step,direction,mode,pad[7];s16 alpha[5];} FadeState788;
extern FadeState788 setup_scene_state;
extern void (*setup_panel_initializers[])(void);
u8 setup_transition_panels_tick(u8 mode){
s32 idx=0;
if(mode==0)idx=0;
else if(mode==2)idx=0;
else if(mode==4)idx=1;
else if(mode==7)idx=2;
else if(mode==9)idx=3;
else if(mode==12)idx=3;
if(setup_scene_state.direction==1)idx=(u8)(idx+1);
if(mode==0){
 if(setup_scene_state.step==0){
 if(setup_scene_state.mode==0){setup_scene_state.step=0;setup_scene_state.state=2;return 1;}
 else if(setup_scene_state.mode==1){setup_scene_state.step++;donezero:return 0;}
 else if(setup_scene_state.mode==2){setup_scene_state.step=0;setup_scene_state.state=12;}
 }else{
 setup_scene_state.alpha[idx]+=16;
 if(setup_scene_state.alpha[idx]>=240){setup_scene_state.alpha[idx]=255;setup_scene_state.step=0;return 1;}
 }
 goto donezero;
}
switch((s32)setup_scene_state.step){
case 0:
 if(mode==2 && idx==1){setup_scene_state.step++;goto donezero;}
 setup_scene_state.alpha[idx]-=16;
 if(setup_scene_state.alpha[idx]<16){setup_scene_state.alpha[idx]=0;setup_scene_state.step++;}
 goto donezero;
case 1:
 if(setup_scene_state.direction==1)setup_panel_initializers[idx-1]();else setup_panel_initializers[idx+1]();
 setup_scene_state.step++;goto donezero;
case 2:
 if(setup_scene_state.direction==1)idx=(u8)(idx-1);else idx=(u8)(idx+1);
 setup_scene_state.alpha[idx]+=16;
 if(setup_scene_state.alpha[idx]>=240){setup_scene_state.alpha[idx]=255;setup_scene_state.step++;}
 goto donezero;
default:setup_scene_state.step=0;return 1;
}
}