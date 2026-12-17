typedef struct {u8 pad[0x58];s16 x,y;u8 gap[2],index,mode;u8 data[24];} State5;
typedef s32(*Step5)(void*,s32,s32);
extern State5 system_menu_work;
extern struct{u8 pad[0x48];Step5 up,down;} D_0893C00C;
enum Result { ZERO, ONE }; enum Result system_menu_fade_out_step(void){
 s32 r;
 if(system_menu_work.mode==1)system_menu_work.x=0;
 if(system_menu_work.mode!=2){
 r=D_0893C00C.down(&system_menu_work.x,31,0);
 system_menu_work.y=system_menu_work.x*152/255;
 switch(r){default:return 1;case 0:break;}
 }else{return 1;}
 return 0;
}