typedef struct {u8 state,flag,id,pad;u8 data[16];} Part25;
typedef struct {u8 pad[8];Part25 part;} Obj25;
typedef struct {u8 pad[0x48];s32 (*up)(void*,s32,s32);s32 (*down)(void*,s32,s32);} Call25;
extern Call25 D_0893C00C;void board_build_tile_popup(Obj25*,u8);
s32 board_tile_popup_step(Obj25 *o,u8 id,u8 active){
Part25*p=&o->part;s32 result=0; s32 state=p->state;
switch(state){
case 0:if(id>=64)D_0893C00C.down(p->data,16,0);else{board_build_tile_popup(o,id);p->flag=1;p->state=1;}break;
case 1:if(D_0893C00C.up(p->data,16,255))p->state=2;break;
case 2:if(!active||id!=p->id)p->state=3;break;
case 3:if(!active){if(D_0893C00C.down(p->data,16,0))p->state=5;}else p->state=0;break;
default:if(active)p->state=0;result=1;break;
}return result;
}