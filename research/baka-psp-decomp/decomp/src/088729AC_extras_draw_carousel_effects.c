typedef struct{u8 pad[0x5fe];s16 alpha;u8 pad600[14];u8 tick;} State;
extern State extras_menu_state;
extern u8 D_00FFFFFF;
extern u8 extras_carousel_effect_alpha[];
extern s16 extras_carousel_effect_positions[];
extern void sprite_draw_id_at(s32,s16,s16,s32,u32);
void extras_draw_carousel_effects(void){
State *state=&extras_menu_state; u8 t; s32 nt,i,j,offset,mask;u8 *alpha;s16 *xy;u32 color;s32 id;
nt=state->tick+1;state->tick=nt;
if((nt&255)>=60)state->tick=0;
t=state->tick;
if(t>=20){
t=(t-20)/4;
if(t<10){
i=0;mask=65535;alpha=extras_carousel_effect_alpha+t*4;offset=0;
do{ s32 a=*alpha;
if(a>0){color=((state->alpha*a/255)<<24)|0xffffff;id=i+40;j=0;id&=65535;xy=(s16*)(offset+(u32)extras_carousel_effect_positions);
do{sprite_draw_id_at(id,xy[0],xy[1],mask,color);j++;xy+=2;}while(j<4);
}
i++;alpha++;offset+=16;
}while(i<3);
}
}
}