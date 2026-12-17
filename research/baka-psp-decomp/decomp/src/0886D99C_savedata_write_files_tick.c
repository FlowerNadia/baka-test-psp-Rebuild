typedef struct{u8 p0[8];u8*buf;u8 pc[32];s32 error;u8 p30[2065];u8 state;u8 p842[37];u8 flag;} StateD99;
extern u8 D_00072800[];extern StateD99 savedata_work;
extern s32 savedata_write_named_file_tick(s32,s32,void*,u32);
s32 savedata_write_files_tick(s32 arg){
s32 r,a,b;
switch(savedata_work.state){
case 0:
a=3;if(arg)a=2;b=2;if(savedata_work.flag)b=0;
r=savedata_write_named_file_tick(a,b,savedata_work.buf,8192);
if(r==1)savedata_work.state++;else if(r==-5)savedata_work.state=97;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;
break;
case 1:savedata_work.state=80;break;
case 80:
r=1;if(arg)r=savedata_write_named_file_tick(3,1,savedata_work.buf+8192,(u32)D_00072800);
if(r==1){savedata_work.state=0;return 1;}else if(r==-5)savedata_work.state=97;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;
break;
case 97:savedata_work.error=100;savedata_work.state=0;return -99;
case 98:savedata_work.error=104;savedata_work.state=0;return -1;
case 99:savedata_work.state=0;return -99;
default:savedata_work.state=0;break;
}
return 0;
}