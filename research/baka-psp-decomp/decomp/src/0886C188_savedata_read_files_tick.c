typedef struct{u8 p0[8];u8*buf;u8 pc[32];s32 error;u8 p30[2065];u8 state;} C188;
extern u8 D_00072800[];
extern C188 savedata_work;
extern s32 savedata_read_named_file_tick(s32,s32,void*,u32);
s32 savedata_read_files_tick(s32 arg){
 s32 r;
 switch(savedata_work.state){
 case 0:savedata_work.state=80;break;
 case 80:
 r=1;if(arg)r=savedata_read_named_file_tick(2,1,savedata_work.buf+8192,(u32)D_00072800);
 if(r==1)savedata_work.state=90;else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;break;
 case 90:
 r=savedata_read_named_file_tick(3,0,savedata_work.buf,8192);
 if(r==1){savedata_work.state=0;return 1;}else if(r==-1)savedata_work.state=98;else if(r==-99)savedata_work.state=99;break;
 case 98:savedata_work.error=105;savedata_work.state=0;return -1;
 case 99:savedata_work.state=0;return -99;
 default:savedata_work.state=0;break;
 }
 return 0;
}