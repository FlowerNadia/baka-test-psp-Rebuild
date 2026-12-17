typedef struct {u8 pad[16];s8 dir;u8 pad1[3];s16 pos,target;u8 timer,frame;u8 pad2[12];u8 anim,atime;} UI5;
extern UI5 D_08B0FEF8;extern s32 (*D_0893C00C[])();
u8 battle_step_sway(void){s32 t,done=0; s8 dir;
t=D_08B0FEF8.timer+1;D_08B0FEF8.timer=t;
if((u8)t>=4){t=D_08B0FEF8.frame+1;D_08B0FEF8.timer=4;D_08B0FEF8.frame=t;
if((u8)t>=4){D_08B0FEF8.timer=0;D_08B0FEF8.frame=0;}}else{dir=D_08B0FEF8.dir;
if(dir==1){t=D_08B0FEF8.pos+10;D_08B0FEF8.pos=t;if((s16)t>=D_08B0FEF8.target){D_08B0FEF8.pos=D_08B0FEF8.target;done=1;}}
else{t=D_08B0FEF8.pos-10;D_08B0FEF8.pos=t;if((s16)t<=D_08B0FEF8.target){D_08B0FEF8.pos=D_08B0FEF8.target;done=1;}}
if(done){D_08B0FEF8.pos=D_08B0FEF8.target;D_08B0FEF8.dir=-dir;
D_0893C00C[5](D_0893C00C[20]());
D_08B0FEF8.target=D_0893C00C[6](30)+10;
D_08B0FEF8.target=D_08B0FEF8.target*D_08B0FEF8.dir;return 1;
}else{t=D_08B0FEF8.atime+1;D_08B0FEF8.atime=t;if((u8)t>=4){D_08B0FEF8.atime=0;t=D_08B0FEF8.anim+1;D_08B0FEF8.anim=t;if((u8)t>=4)D_08B0FEF8.anim=0;}}}return 0;}